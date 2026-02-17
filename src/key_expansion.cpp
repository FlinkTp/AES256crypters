#include "aes256.hpp"
unsigned int Block_AES256::rot_word(unsigned int x,unsigned int times)
{
    for(int i=0;i<times;++i)
        x=((x<<8)&0xffffff00)|((x>>24)&0xff);
    return x;
}
unsigned int Block_AES256::sub_word(unsigned int x)
{
    unsigned int res=0;
    for(int i=0;i<4;++i)
    {
        res<<=8;
        res|=s_box[(x>>24)&0xff];
        x<<=8;
    }
    return res;
}
void Block_AES256::key_expansion()
{
    for(int i=0;i<8;++i)
        ex_key[i]=key.dword[i];
    for(int i=8;i<60;++i)
    {
        if(i%8==0)
            ex_key[i]=ex_key[i-8]^sub_word(rot_word(ex_key[i-1],1))^rcon[i/8];
        else if(i%8==4)
            ex_key[i]=ex_key[i-8]^sub_word(ex_key[i-1]);
        else
            ex_key[i]=ex_key[i-8]^ex_key[i-1];
    }
}