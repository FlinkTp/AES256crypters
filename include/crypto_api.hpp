#ifndef _CRYPTO_API_HPP_
#define _CRYPTO_API_HPP_
using create_t=void* (*)(int,int,int);
using delete_t=void (*)(void *);
using handlefile_t=int (*)(void*,const char*,const char*,const char*);
#endif