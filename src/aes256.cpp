#include "aes256.hpp"
#include <cstring>
int Block_AES256::set_key(std::string s_key)
{
    if(s_key.length()!=32)
        return -1;
    memcpy(key.byte,s_key.c_str(),32);
    for(int i=0;i<8;++i)
    {
        key.dword[i]=0;
        for(int j=0;j<4;++j)
            key.dword[i]=(key.dword[i]<<8)+key.byte[i*4+j];
    }
    return 0;
}
int Block_AES256::set_cipher(std::string s_cipher)
{
    if(s_cipher.length()!=16)
        return -1;
    memcpy(cipher,s_cipher.c_str(),16);
    for(int i=0;i<16;++i)
        stat[i%4][i/4]=cipher[i];
    return 0;
}
int Block_AES256::set_plain(std::string s_plain)
{
    if(s_plain.length()!=16)
        return -1;
    memcpy(plain,s_plain.c_str(),16);
    for(int i=0;i<16;++i)
        stat[i%4][i/4]=plain[i];
    return 0;
}
std::string Block_AES256::get_cipher() const
{
    std::string res;
    for(int i=0;i<16;++i)
        res.push_back(static_cast<char>(cipher[i]));
    return res;
}
std::string Block_AES256::get_plain() const
{
    std::string res;
    for(int i=0;i<16;++i)
        res.push_back(static_cast<char>(plain[i]));
    return res;
}