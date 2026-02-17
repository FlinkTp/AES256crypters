#ifndef _BLOCK_PADDING_HPP_
#define _BLOCK_PADDING_HPP_
#include <string>
class PKCS7
{
public:
    static std::string encrypt(std::string cipher)
    {
        char fill=16-cipher.length()%16;
        for(int i=0;i<fill;++i)
            cipher.push_back(fill);
        return cipher;
    }
    static std::string decrypt(std::string plain)
    {
        for(int i=15,k=plain[15]-1;i>=0&&k>=0;--i,--k)
            if(plain[i]!=plain[15])
                return plain;
        return plain.substr(0,16-plain[15]);
    }
};
class ISOIEC7816_4
{
public:
    static std::string encrypt(std::string cipher)
    {
        int blank=16-cipher.length()%16;
        cipher.push_back(0x80);
        for(int i=1;i<blank;++i)
            cipher.push_back(0);
        return cipher;
    }
    static std::string decrypt(std::string plain)
    {
        int pos=16;
        for(int i=15;i>=0;--i)
            if(static_cast<unsigned char>(plain[i])==0x80)
            {
                pos=i;
                break;
            }
        return plain.substr(0,pos);
    }
};
class ANSIX923
{
public:
    static std::string encrypt(std::string cipher)
    {
        char fill=16-cipher.length()%16;
        for(int i=0;i<fill-1;++i)
            cipher.push_back(0);
        cipher.push_back(fill);
        return cipher;
    }
    static std::string decrypt(std::string plain)
    {
        if(plain[15]<=0||plain[15]>16)
            return plain;
        for(int i=16-plain[15];i<15;++i)
            if(plain[i]!=0x00)
                return plain;
        return plain.substr(0,16-plain[15]);
    }
};
class ZeroPadding
{
public:
    static std::string encrypt(std::string cipher)
    {
        int blank=16-cipher.length()%16;
        if(blank==16)
            return cipher;
        for(int i=0;i<blank;++i)
            cipher.push_back(0);
        return cipher;
    }
    static std::string decrypt(std::string plain)
    {
        for(int i=plain.length()-1;i>=0;--i)
            if(plain[i]==0)
                return plain.substr(0,i);
        return plain;
    }
};
#endif