#ifndef _EXAES256_HPP_
#define _EXAES256_HPP_
#include "aes256.hpp"
#include "block_padding.hpp"
#include <stdexcept>
class AES256
{
public:
    virtual void set_cipher(std::string ci)=0;
    virtual void set_plain(std::string pl)=0;
    virtual void set_key(std::string k)=0;
    virtual std::string get_cipher() const=0;
    virtual std::string get_plain() const=0;
    virtual void encrypt()=0;
    virtual void decrypt()=0;
    virtual ~AES256()=default;
};
template <class TextPaddingMode>
class AES256_ECB : public AES256
{
public:
    void set_cipher(std::string ci) override
    { cipher=ci; }
    void set_plain(std::string pl) override
    { plain=pl; }
    void set_key(std::string k) override
    { 
        if(k.length()==32)
            key=k; 
        else
            throw std::runtime_error("Invalid key size!");
    }
    std::string get_cipher() const override
    { return cipher; }
    std::string get_plain() const override
    { return plain; }
    void encrypt() override;
    void decrypt() override;
private:
    std::string cipher;
    std::string plain;
    std::string key;
    Block_AES256 crypt_box;
};
template <class TextPaddingMode>
class AES256_CBC : public AES256
{
public:
    void set_cipher(std::string ci) override
    { cipher=ci; }
    void set_plain(std::string pl) override
    { plain=pl; }
    void set_key(std::string k) override
    { 
        if(k.length()==32)
            key=k; 
        else
            throw std::runtime_error("Invalid key size!");
    }
    void set_IV(std::string vec)
    { 
        if(vec.length()==16)
            memcpy(IV,vec.c_str(),16); 
        else
            throw std::runtime_error("Invalid IV size!");
    }
    void generate_IV();
    std::string get_cipher() const override
    { return cipher; }
    std::string get_plain() const override
    { return plain; }
    void encrypt() override;
    void decrypt() override;
private:
    unsigned char IV[16];
    std::string cipher;
    std::string plain;
    std::string key;
    Block_AES256 crypt_box;
};
#include "exaes256.tpp"
#endif