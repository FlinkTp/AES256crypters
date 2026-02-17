#include "core_imp.hpp"
#include <iostream>
#include <fstream>
using std::cout;
using std::cin;
using std::string;
static AES256_ECB<PKCS7> x1;static AES256_ECB<ISOIEC7816_4> x2;
static AES256_ECB<ANSIX923> x3;static AES256_ECB<ZeroPadding> x4;
static AES256_CBC<PKCS7> x5;static AES256_CBC<ISOIEC7816_4> x6;
static AES256_CBC<ANSIX923> x7;static AES256_CBC<ZeroPadding> x8;
static AES256 *crypters[]={&x1,&x2,&x3,&x4,&x5,&x6,&x7,&x8};
Implimentation::Implimentation(int num)
{
    opt_v=num>>1;
    direct=num&1;
    crypter=crypters[num>>1];
}
int Implimentation::crypto(const char* infile,const char* outfile,const char* keyfile)
{
    std::ifstream fin(infile,std::ios::binary),fkey(keyfile,std::ios::binary);
    if (!fin) throw std::runtime_error("Cannot open input file");
    if (!fkey) throw std::runtime_error("Cannot open key file");

    std::ofstream fout(outfile,std::ios::binary);
    if (!fout) throw std::runtime_error("Cannot open output file");

    string in,k,c,p,ou;
    unsigned char x;
    while(fin.read(reinterpret_cast<char*>(&x),1))
        in.push_back(x);
    while(fkey.read(reinterpret_cast<char*>(&x),1))
        k.push_back(x);

    // FIX: Truncate key to 32 bytes if it is longer (e.g. because of newline)
    if (k.length() > 32)
        k.resize(32);
    
    if (k.length() != 32) {
        std::string msg = "Invalid key size: " + std::to_string(k.length());
        throw std::runtime_error(msg);
    }

    auto crypter=crypters[opt_v];
    crypter->set_key(k);
    if(direct==0)
    {
        crypter->set_plain(in);
        crypter->encrypt();
        ou=crypter->get_cipher();
        fout.write(ou.data(),ou.size());
    }
    else if(direct==1)
    {
        crypter->set_cipher(in);
        crypter->decrypt();
        ou=crypter->get_plain();
        fout.write(ou.data(),ou.size());
    }
    else
        return -1;
    return 0;
}
COREAPI void* create_core(void* num)
{
    try
    {
        size_t *v=static_cast<size_t*>(num);
        int idx=v[3];
        // FIX: idx contains direction bit, so we check if (idx >> 1) is within [0, 8)
        if((idx>>1)<0 || (idx>>1)>=8)
            return nullptr;
        CorePack* ctx=new CorePack;
        ctx->impl=new Implimentation(idx);
        return ctx;
    }
    catch(...)
    {
        std::cerr<<"core.dll(create): Runtime Error."<<std::endl;
        return nullptr;
    }
}
COREAPI int handle_core(void *ctx,void *num)
{
    try
    {
        size_t *v=static_cast<size_t*>(num);
        if (!ctx) throw std::runtime_error("Context is null");
        return static_cast<CorePack*>(ctx)->impl
            ->crypto(reinterpret_cast<const char *>(v[0]),
            reinterpret_cast<const char *>(v[1]),
            reinterpret_cast<const char *>(v[2]));
    }
    catch(const std::exception& e)
    {
        std::cerr<<"core.dll(handle): " << e.what() << std::endl;
        return -1;
    }
    catch(...)
    {
        std::cerr<<"core.dll(handle): Runtime Error."<<std::endl;
        return -1;
    }
}
COREAPI void delete_core(void *ctx)
{
    if(!ctx)
        return;
    delete static_cast<CorePack*>(ctx)->impl;
    delete static_cast<CorePack*>(ctx);
}