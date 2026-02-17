#include "aes256.hpp"
void Block_AES256::encrypt()
{
    key_expansion();
    add_round_key(0);
    for(int r=1;r<15;++r)
    {
        sub_bytes();
        shift_rows();
        if(r!=14)
            mix_columns();
        add_round_key(r);
    }
    int k=0;
    for(int i=0;i<4;++i)
        for(int j=0;j<4;++j)
            cipher[k++]=stat[j][i];
}
void Block_AES256::decrypt()
{
    key_expansion();
    add_round_key(14);
    for(int r=13;r>=0;--r)
    {
        inv_shift_rows();
        inv_sub_bytes();
        add_round_key(r);
        if(r!=0)
            inv_mix_columns();
    }
    int k=0;
    for(int i=0;i<4;++i)
        for(int j=0;j<4;++j)
            plain[k++]=stat[j][i];
}