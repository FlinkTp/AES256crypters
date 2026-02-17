#include <iostream>
#include "crypto_api.hpp"
#include <windows.h>
using std::cout;
using std::cin;
using std::string;
int main()
{
    HMODULE handle=LoadLibraryA("api.dll");
    if(!handle)
    {
        std::cerr<<"main.exe: cannot load api.dll."<<std::endl;
        return 1;
    }
    auto CREATEAES=(create_t)GetProcAddress(handle,"aes_create");
    auto DELETEAES=(delete_t)GetProcAddress(handle,"aes_delete");
    auto HANDLEAES=(handlefile_t)GetProcAddress(handle,"aes_handle_file");
    if(!(CREATEAES&&DELETEAES&&HANDLEAES))
    {
        std::cerr<<"main.exe: cannot load library functions."<<std::endl;
        return 2;
    }
    int mode,pad,op,edcry;
    string ifile,ofile,kfile;
    cout<<"-- Choose AES256 function --\n";
    cout<<" 1. encrypt\n";
    cout<<" 2. decrypt\n";
    cout<<"CHOOSE: ";
    cin>>edcry;
    cout<<"-- Choose AES256 encrypt/decrypt mode --\n";
    cout<<" 1. AES256-ECB\n";
    cout<<" 2. AES256-CBC (random IV, attatched to ciphertext)\n";
    cout<<"CHOOSE: ";
    cin>>mode;
    cout<<"-- Choose AES256 Padding mode --\n";
    cout<<" 1. PKCS#7\n";
    cout<<" 2. ISO-IEC 7816-4\n";
    cout<<" 3. ANSI X.923\n";
    cout<<" 4. ZeroPadding(DO NOT RECOMMEND)\n";
    cout<<"CHOOSE: ";
    cin>>pad;
    cout<<"Input file name(with extension) : ";
    cin>>ifile;
    cout<<"Output file name(with extension): ";
    cin>>ofile;
    cout<<"Key file name (with extension)  : ";
    cin>>kfile;
    void *obj=CREATEAES(mode,pad,edcry-1);
    int res=HANDLEAES(obj,ifile.c_str(),ofile.c_str(),kfile.c_str());
    DELETEAES(obj);
    FreeLibrary(handle);
    if(res==-1)
        std::cerr<<"main.exe: Exception occurred!"<<std::endl;
    getchar();getchar();
    return 0;
}