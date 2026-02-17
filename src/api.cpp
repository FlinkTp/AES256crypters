#include "core_imp.hpp"
#include <iostream>
#define CTXAPI extern "C"
struct AES_CTX
{
    void* impl;
    size_t* args;
};
CTXAPI void* aes_create(int mode,int padding,int dir)
{
    try
    {
        int idx=((mode-1)*4+padding-1);
        if(idx<0||idx>=8)
            return nullptr;
        AES_CTX* ctx=new AES_CTX;
        ctx->args=new size_t[4];
        ctx->args[3]=(idx<<1)|dir;
        ctx->impl=create_core(ctx->args);
        return ctx;
    }
    catch(...)
    {
        std::cerr<<"api.dll(create): Runtime Error."<<std::endl;
        return nullptr;
    }
}
CTXAPI void aes_delete(void *ctx)
{
    if(!ctx)
        return;
    delete_core(static_cast<AES_CTX*>(ctx)->impl);
    delete[] static_cast<AES_CTX*>(ctx)->args;
    delete static_cast<AES_CTX*>(ctx);
}
CTXAPI int aes_handle_file(void* ctx,const char* infile,const char* outfile,const char* keyfile)
{
    try
    {
        static_cast<AES_CTX*>(ctx)->args[0]=reinterpret_cast<size_t>(infile);
        static_cast<AES_CTX*>(ctx)->args[1]=reinterpret_cast<size_t>(outfile);
        static_cast<AES_CTX*>(ctx)->args[2]=reinterpret_cast<size_t>(keyfile);
        return handle_core(static_cast<AES_CTX*>(ctx)->impl,static_cast<AES_CTX*>(ctx)->args);
    }
    catch(...)
    {
        std::cerr<<"api.dll(handle): Runtime Error."<<std::endl;
        return -1;
    }
}