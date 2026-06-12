// simulator.cpp — Minimal single-cycle MIPS simulator
// Build: g++ -std=c++17 -O2 -o mips_sim simulator.cpp
// Run  : ./mips_sim buy_sell.hex [--trace]

#include <bits/stdc++.h>
using namespace std;

constexpr uint32_t MEM_SIZE = 8192;
constexpr uint32_t DATA_BASE = 0x1000;

constexpr uint32_t OP_R   = 0x00;
constexpr uint32_t OP_ADDI= 0x08;
constexpr uint32_t OP_LW  = 0x23;
constexpr uint32_t OP_SW  = 0x2B;
constexpr uint32_t OP_BEQ = 0x04;
constexpr uint32_t OP_BNE = 0x05;
constexpr uint32_t OP_J   = 0x02;
constexpr uint32_t OP_LUI = 0x0F;
constexpr uint32_t OP_ORI = 0x0D;

constexpr uint32_t FN_SLL = 0x00;
constexpr uint32_t FN_ADD = 0x20;
constexpr uint32_t FN_SUB = 0x22;
constexpr uint32_t FN_AND = 0x24;
constexpr uint32_t FN_OR  = 0x25;
constexpr uint32_t FN_SLT = 0x2A;

struct CPU {
    int32_t r[32]{};
    uint32_t pc = 0;
    uint64_t cycles = 0;
    bool trace = false;
    vector<uint8_t> mem;
    vector<uint32_t> imem;
};

int32_t sext16(uint32_t x) { return (int32_t)(int16_t)x; }

string hex8(uint32_t x) {
    stringstream ss;
    ss << "0x" << uppercase << hex << setw(8) << setfill('0') << x;
    return ss.str();
}

/* ---------------------------
   LOAD HEX — ALWAYS HEX MODE
   Even "123" is treated as 0x123
---------------------------- */
vector<uint32_t> load_hex(const string& file) {
    ifstream f(file);
    if (!f) { cerr << "Cannot open " << file << "\n"; exit(1); }

    vector<uint32_t> v;
    string line;

    while (getline(f, line)) {
        if (line.empty()) continue;

        size_t l = line.find_first_not_of(" \t\r\n");
        size_t r = line.find_last_not_of(" \t\r\n");
        if (l == string::npos) continue;
        string s = line.substr(l, r - l + 1);

        if (s.size() >= 2 && s[0]=='0' && (s[1]=='x' || s[1]=='X'))
            s = s.substr(2);

        uint32_t word = 0;
        stringstream ss;
        ss << hex << s;
        ss >> word;

        v.push_back(word);
    }
    return v;
}

/* ---------------------------
   Memory helpers
---------------------------- */
void check_addr(uint32_t addr) {
    if (addr % 4 != 0 || addr + 3 >= MEM_SIZE) {
        cerr << "Bad memory access at " << hex8(addr) << "\n";
        exit(1);
    }
}

int32_t lw_mem(const CPU& c, uint32_t addr) {
    check_addr(addr);
    return (int32_t)(
        (uint32_t)c.mem[addr] |
        ((uint32_t)c.mem[addr+1] << 8) |
        ((uint32_t)c.mem[addr+2] << 16) |
        ((uint32_t)c.mem[addr+3] << 24)
    );
}

void sw_mem(CPU& c, uint32_t addr, int32_t val) {
    check_addr(addr);
    uint32_t u = (uint32_t)val;
    c.mem[addr]   = u & 0xFF;
    c.mem[addr+1] = (u >> 8) & 0xFF;
    c.mem[addr+2] = (u >> 16) & 0xFF;
    c.mem[addr+3] = (u >> 24) & 0xFF;
}

/* ---------------------------
   Preload sample data
---------------------------- */
void preload(CPU& c) {
    vector<int32_t> prices = {7,1,5,3,6,4};
    uint32_t a = DATA_BASE;

    for (int32_t x : prices) {
        sw_mem(c, a, x);
        a += 4;
    }

    sw_mem(c, a, prices.size());  // n
    sw_mem(c, a + 4, 0);          // profit_result
}

/* ---------------------------
   Execute one instruction
---------------------------- */
uint32_t step(CPU& c) {
    uint32_t idx = c.pc / 4;
    if (idx >= c.imem.size()) {
        cerr << "PC out of range\n";
        exit(1);
    }

    uint32_t w = c.imem[idx];
    uint32_t pc_next = c.pc + 4;

    uint32_t op=(w>>26)&0x3F;
    uint32_t rs=(w>>21)&0x1F;
    uint32_t rt=(w>>16)&0x1F;
    uint32_t rd=(w>>11)&0x1F;
    uint32_t sh=(w>>6)&0x1F;
    uint32_t fn=w&0x3F;
    uint32_t imm=w&0xFFFF;
    uint32_t tgt=w&0x03FFFFFF;

    int32_t a=c.r[rs], b=c.r[rt];
    int32_t si=sext16(imm);

    if (c.trace)
        cout << "[Cycle " << c.cycles+1 << "] PC=" << hex8(c.pc)
             << " Instr=" << hex8(w) << "\n";

    if (op==OP_R) {
        int32_t res=0;
        if (fn==FN_SLL) res=(int32_t)((uint32_t)b<<sh);
        else if (fn==FN_ADD) res=a+b;
        else if (fn==FN_SUB) res=a-b;
        else if (fn==FN_AND) res=a&b;
        else if (fn==FN_OR)  res=a|b;
        else if (fn==FN_SLT) res=(a<b)?1:0;
        else { cerr<<"Unsupported R-type\n"; exit(1); }

        if (rd) c.r[rd]=res;
    }
    else if (op==OP_LUI) {
        if (rt) c.r[rt]=(int32_t)((uint32_t)imm<<16);
    }
    else if (op==OP_ORI) {
        if (rt) c.r[rt]=(int32_t)((uint32_t)a|(uint32_t)imm);
    }
    else if (op==OP_ADDI) {
        if (rt) c.r[rt]=a+si;
    }
    else if (op==OP_LW) {
        uint32_t addr=a+si;
        if (rt) c.r[rt]=lw_mem(c,addr);
    }
    else if (op==OP_SW) {
        uint32_t addr=a+si;
        sw_mem(c,addr,b);
    }
    else if (op==OP_BEQ) {
        if (a==b) pc_next=c.pc+4+(si<<2);
    }
    else if (op==OP_BNE) {
        if (a!=b) pc_next=c.pc+4+(si<<2);
    }
    else if (op==OP_J) {
        pc_next=(c.pc&0xF0000000)|(tgt<<2);
    }
    else {
        cerr<<"Unsupported opcode\n";
        exit(1);
    }

    c.r[0]=0;
    c.cycles++;
    return pc_next;
}

void run(CPU& c) {
    uint32_t prev=0xFFFFFFFF;
    int repeat=0;

    while (c.cycles < 100000) {
        if (c.pc==prev) {
            if (++repeat>=3) break;
        } else repeat=0;

        prev=c.pc;
        c.pc=step(c);
    }
}

int main(int argc,char* argv[]) {
    if (argc<2) {
        cout<<"Usage: "<<argv[0]<<" file.hex [--trace]\n";
        return 1;
    }

    string file=argv[1];
    bool trace=(argc>=3 && string(argv[2])=="--trace");

    CPU c;
    c.mem.assign(MEM_SIZE,0);
    c.imem=load_hex(file);
    c.trace=trace;

    preload(c);
    run(c);

    uint32_t profit_addr=DATA_BASE+24+4;
    cout<<"\nCycles: "<<c.cycles<<"\n";
    cout<<"profit_result @ "<<hex8(profit_addr)
        <<" = "<<lw_mem(c,profit_addr)<<"\n";

    return 0;
}