#include "aes256.hpp"
unsigned char Block_AES256::gf_mul(unsigned char a,unsigned char b)
{
    unsigned char res=0;
    while(b)
    {
        if(b&1)
            res^=a;
        bool msb=a&0x80;
        a<<=1;
        if(msb)
            a^=0x1b;
        b>>=1;
    }
    return res;
}
void Block_AES256::sub_bytes()
{
    for(int i=0;i<4;++i)
        for(int j=0;j<4;++j)
            stat[i][j]=s_box[stat[i][j]];
}
void Block_AES256::shift_rows()
{
    for(int i=0;i<4;++i)
    {
        unsigned char tmp[4];
        for(int j=0;j<4;++j)
            tmp[j]=stat[i][(i+j)%4];
        for(int j=0;j<4;++j)
            stat[i][j]=tmp[j];
    }
}
void Block_AES256::mix_columns()
{
    unsigned char change[4][4];
    for(int i=0;i<4;++i)
        for(int j=0;j<4;++j)
        {
            unsigned char cur=0;
            for(int k=0;k<4;++k)
                cur^=gf_mul(enc_matrix[i][k],stat[k][j]);
            change[i][j]=cur;
        }
    for(int i=0;i<4;++i)
        for(int j=0;j<4;++j)
            stat[i][j]=change[i][j];
}
void Block_AES256::add_round_key(unsigned int round)
{
    for(int i=0;i<4;++i)
    {
        unsigned int cur_dword=ex_key[round*4+i];
        for(int j=0;j<4;++j)
            stat[j][i]^=(cur_dword>>(24-(j<<3)))&0xff;
    }
}