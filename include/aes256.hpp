#ifndef _AES256_HPP_
#define _AES256_HPP_
#include <string>
class Block_AES256
{
public:
    struct block_type
    {
        unsigned char byte[32];
        unsigned int dword[8];
    };
    Block_AES256()=default;
    static unsigned int rot_word(unsigned int x,unsigned int times);
    static unsigned int sub_word(unsigned int x);
    static unsigned char gf_mul(unsigned char a,unsigned char b);
    int set_key(std::string);
    int set_cipher(std::string);
    int set_plain(std::string);
    std::string get_cipher() const;
    std::string get_plain() const;
    void encrypt();
    void decrypt();
    void key_expansion();
    void sub_bytes();
    void shift_rows();
    void mix_columns();
    void inv_sub_bytes();
    void inv_shift_rows();
    void inv_mix_columns();
    void add_round_key(unsigned int round);
private:
    static const unsigned char s_box[256];
    static const unsigned char inv_s_box[256];
    static const unsigned int rcon[8];
    static const unsigned char enc_matrix[4][4];
    static const unsigned char dec_matrix[4][4];
    block_type key;
    unsigned char cipher[16];
    unsigned char plain[16];
    unsigned int ex_key[60];
    unsigned char stat[4][4];
};
#endif