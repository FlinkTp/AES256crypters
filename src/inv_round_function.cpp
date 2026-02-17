#include "aes256.hpp"
void Block_AES256::inv_sub_bytes()
{
    for(int i=0;i<4;++i)
        for(int j=0;j<4;++j)
            stat[i][j]=inv_s_box[stat[i][j]];
}
void Block_AES256::inv_shift_rows()
{
    for(int i=0;i<4;++i)
    {
        unsigned char tmp[4];
        for(int j=0;j<4;++j)
            tmp[j]=stat[i][(j-i+4)%4];
        for(int j=0;j<4;++j)
            stat[i][j]=tmp[j];
    }
}
void Block_AES256::inv_mix_columns()
{
    unsigned char change[4][4];
    for(int i=0;i<4;++i)
        for(int j=0;j<4;++j)
        {
            unsigned char cur=0;
            for(int k=0;k<4;++k)
                cur^=gf_mul(dec_matrix[i][k],stat[k][j]);
            change[i][j]=cur;
        }
    for(int i=0;i<4;++i)
        for(int j=0;j<4;++j)
            stat[i][j]=change[i][j];
}