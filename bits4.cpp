#include <stdio.h>
#include <iostream>
#include <chrono>
//Modified SHA ===========================
//No padding or parsing required due to the fact that
//all the inputs are of exact required bit length
//ROTL n(x)=(x << n)|(x >> w - n)
//First Ch, then Parity, then Maj, then Parity

typedef struct{
    unsigned H0 = 0x67452301; 
    unsigned H1 = 0xefcdab89; 
    unsigned H2 = 0x98badcfe; 
    unsigned H3 = 0x10325476;
    unsigned x, y, z, seed;
    unsigned a, b, c, d; 

    unsigned ConstantK(int t){
        switch(t){
            case 0: 
                return 0x5a827999; 
                break; 
            case 1:
                return 0x6ed9eba1; 
                break; 
            case 2:
                return 0x8f1bbcdc; 
                break;
            case 3:
                return 0xca62c1d6; 
                break;
            default:
                return 0xca62c1d6; 
        }
    }

    unsigned Wt(int t){
        switch(t){
            case 0: 
                return x; 
                break; 
            case 1:
                return y; 
                break; 
            case 2:
                return z; 
                break;
            case 3:
                return seed; 
                break;
            default:
                return x; 
        }
    }

    void Assign(int srcx, int srcy, int srcz, int srcSeed){
        x = (unsigned)(srcx);
        y = (unsigned)(srcy);
        z = (unsigned)(srcz);
        seed = (unsigned)(srcSeed);

        H0 = 0x67452301; 
        H1 = 0xefcdab89; 
        H2 = 0x98badcfe; 
        H3 = 0x10325476;
    } 

    unsigned Ch(unsigned x, unsigned y, unsigned z){
        unsigned chUInt = (x&y) ^ (~(x)&z); 
        return chUInt;
    }

    unsigned Parity(unsigned x, unsigned y, unsigned z){
        unsigned parityUInt = x^y^z; 
        return parityUInt; 
    }

    unsigned Maj(unsigned x, unsigned y, unsigned z){
        unsigned MajUInt = (x&y)^(x&z)^(y&z); 
        return MajUInt; 
    }

    unsigned ROTL(int n, unsigned x){
        return ((x << n)|(x >> 32 - n));
    }

    //Only 1 run since there is only 1 message block
    unsigned RunSHA(){
        a = H0; 
        b = H1; 
        c = H2; 
        d = H3; 
        unsigned T; 

        for(int i=0; i < 4; i++){
            T = (ROTL(5, a) + Ch(b,c,d) + ConstantK(0) + Wt(i)); 
            d = c;
            c = ROTL(30, b); 
            b = a; 
            a = T; 
        }
        for(int i=0; i < 4; i++){
            T = (ROTL(5, a) + Parity(b,c,d) + ConstantK(1) + Wt(i)); 
            d = c;
            c = ROTL(30, b); 
            b = a; 
            a = T; 
        }
        for(int i=0; i < 4; i++){
            T = (ROTL(5, a) + Maj(b,c,d) + ConstantK(2) + Wt(i)); 
            d = c;
            c = ROTL(30, b); 
            b = a; 
            a = T; 
        }
        for(int i=0; i<4; i++){
            T = (ROTL(5, a) + Parity(b,c,d) + ConstantK(3) + Wt(i)); 
            d = c;
            c = ROTL(30, b); 
            b = a; 
            a = T; 
        }
        
        H0 = a + H0; 
        H1 = b + H1; 
        H2 = c + H2; 
        H3 = d + H3; 
        
        return (H0^H1^H2^H3); 
    }

} SoullessSHA; 


unsigned HackSHA(unsigned x, unsigned y, unsigned z, unsigned seed) {
    x = ((x&y) ^ (~(x)&z)) + ((x << 5)|(x >> 32 - 5)) + 0x5a827999;
    x *= 0x10325476; 
    x ^= (x >> 16)|(x << 16);
    z *= 0x85ebca6b * x;
    z ^= (z >> 16)|(z << 16);
    y *= 0xc2b2ae35 * y;
    y ^= (y >> 16)|(y << 16);
    seed *= 0x98badcfe;
    seed ^= (seed >> 16)|(seed << 16);
    return x^y^z^seed;
}

//Random 0-11 from a random string of bits ========================
int NumFromBits(unsigned bitString){
    int count = 3; 
    unsigned save1 = bitString & 0b11u; 
    unsigned save2; 
    bitString >>= 2;

    while(count==3){
        save2 = bitString & 0b11u; 
        count = (int)(save2); 
        bitString >>= 2; 
    }

    save2 <<= 2;

    return (save2|save1);
}


//Main helper functions ===============================================
void CountBits(int* count1, int* count0, unsigned store){
    unsigned checkDigit; 
    for(int i=0; i < 32; i++){
        checkDigit = (store >> i) & 1u;
        if(checkDigit == 1){
            count1[i]++;
        } else {
            count0[i]++; 
        }
    }
}

void DetermineRatio(int* count1, int* count0){
    float ratio = 0; 
    for(int i=0; i < 32; i++){
        if(count0[i]==0){
            ratio = 1; 
        } else {
            ratio = ((float)(count1[i])/count0[i]); 
        }
        printf("Ratio for digit %d: %f\n", i, ratio);
    }
}

void PrintBits(unsigned value) {
    for (int i = 31; i >= 0; --i) {
        unsigned int bit = (value >> i) & 1u;
        printf("%u", bit);
        if (i % 8 == 0) printf(" "); 
    }
    printf("\n");
}



// MAIN ===========================================
int main(){
    int RUNNUM = 1000000;
    SoullessSHA SHA; 
    int count1[32] = {0};
    int count0[32] = {0}; 
    int count12[12] = {0};
    unsigned store; 

    printf("SHA Variation:\n");

    for(int i = 0; i < RUNNUM; i++){
        SHA.Assign(0, 0, i, 41); 
        store = SHA.RunSHA();
        CountBits(count1, count0, store); 
        count12[NumFromBits(store)]++; 
        //PrintBits(store);
    }
    DetermineRatio(count1, count0);

    for(int i=0; i < 12; i++){
        printf("%d: %d\n", i, count12[i]);
    }

    printf("\n\nHackSHA Variation:\n");

    int count1Second[32] = {0};
    int count0Second[32] = {0}; 
    int count12Second[12] = {0};

    for(int i = 0; i < RUNNUM; i++){
        store = HackSHA(0,0,i,13);
        CountBits(count1Second, count0Second, store);
        count12Second[NumFromBits(store)]++; 
    }
    DetermineRatio(count1Second, count0Second);

    for(int i=0; i < 12; i++){
        printf("%d: %d\n", i, count12Second[i]);
    }


    auto start1 = std::chrono::high_resolution_clock::now();
    for(int i=0; i<RUNNUM; i++){
        SHA.Assign(0, 0, i, 41); 
        store = SHA.RunSHA();
    }
    auto end1 = std::chrono::high_resolution_clock::now();

    auto start2 = std::chrono::high_resolution_clock::now();
    for(int i=0; i<RUNNUM; i++){
        store = HackSHA(0,0,i,13);
    }
    auto end2 = std::chrono::high_resolution_clock::now();

    auto start3 = std::chrono::high_resolution_clock::now();
    for(int i=0; i<RUNNUM; i++){
        rand()%12; 
    }
    auto end3 = std::chrono::high_resolution_clock::now();


    auto duration1 = std::chrono::duration_cast<std::chrono::microseconds>(end1 - start1);
    auto duration2 = std::chrono::duration_cast<std::chrono::microseconds>(end2 - start2);
    auto duration3 = std::chrono::duration_cast<std::chrono::microseconds>(end3 - start3);

    double seconds1 = duration1.count() / 1e6;
    double seconds2 = duration2.count() / 1e6;
    double seconds3 = duration3.count() / 1e6;

    printf("SHA Speed: %lf\n", seconds1);
    printf("HackSHA Speed: %lf\n", seconds2);
    printf("Rand and mod: %lf\n", seconds3);

    
    return 0; 
}