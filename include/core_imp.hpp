#include "exaes256.hpp"
#define COREAPI extern "C"
COREAPI void* create_core(void* num);
COREAPI int handle_core(void *ctx,void *num);
COREAPI void delete_core(void *ctx);
class Implimentation
{
public:
    Implimentation(int num);
    int crypto(const char* infile,const char* outfile,const char* keyfile);
private:
    int opt_v;
    int direct;
    AES256* crypter;
};
struct CorePack
{
   Implimentation *impl;
};
