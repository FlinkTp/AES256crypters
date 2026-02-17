#ifndef _EXAES256_TPP_
#define _EXAES256_TPP_
template <class TextPaddingMode>
void AES256_ECB<TextPaddingMode>::encrypt()
{
    cipher.clear();
    int cnt = plain.length() >> 4;
    crypt_box.set_key(key);
    plain = plain.substr(0, cnt << 4)
        + TextPaddingMode::encrypt(plain.substr(cnt << 4));
    cnt = plain.length() >> 4;
    for (int i = 0; i < cnt; ++i)
    {
        crypt_box.set_plain(plain.substr(i << 4, 1 << 4));
        crypt_box.encrypt();
        cipher += crypt_box.get_cipher();
    }
}
template <class TextPaddingMode>
void AES256_ECB<TextPaddingMode>::decrypt()
{
    plain.clear();
    crypt_box.set_key(key);
    int cnt = cipher.length() >> 4;
    for (int i = 0; i < cnt; ++i)
    {
        crypt_box.set_cipher(cipher.substr(i << 4, 1 << 4));
        crypt_box.decrypt();
        if (i != cnt - 1)
            plain += crypt_box.get_plain();
    }
    plain += TextPaddingMode::decrypt(crypt_box.get_plain());
}
template <class TextPaddingMode>
void AES256_CBC<TextPaddingMode>::encrypt()
{
    cipher.clear();
    generate_IV();
    int cnt = plain.length() >> 4;
    crypt_box.set_key(key);
    plain = plain.substr(0, cnt << 4)
        + TextPaddingMode::encrypt(plain.substr(cnt << 4));
    cnt = plain.length() >> 4;
    auto xor_vector = [](const char* lhs, const char* rhs) -> std::string {
        std::string res = "";
        for (int i = 0; i < 16; ++i)
            res.push_back(lhs[i] ^ rhs[i]);
        return res;
        };
    std::string prev = xor_vector(plain.c_str(), reinterpret_cast<const char*>(IV));
    for (int i = 0; i < cnt; ++i)
    {
        crypt_box.set_plain(prev);
        crypt_box.encrypt();
        cipher += crypt_box.get_cipher();
        if (i != cnt - 1)
            prev = xor_vector(plain.c_str() + ((i + 1) << 4),
                crypt_box.get_cipher().c_str());
    }
    cipher = std::string(reinterpret_cast<const char*>(IV), 16) + cipher;
}
template <class TextPaddingMode>
void AES256_CBC<TextPaddingMode>::decrypt()
{
    plain.clear();
    crypt_box.set_key(key);
    memcpy(IV, cipher.c_str(), 16);
    cipher = cipher.substr(16);
    int cnt = cipher.length() >> 4;
    auto xor_vector = [](const char* lhs, const char* rhs) -> std::string {
        std::string res = "";
        for (int i = 0; i < 16; ++i)
            res.push_back(lhs[i] ^ rhs[i]);
        return res;
        };
    std::string tmp = std::string(reinterpret_cast<const char*>(IV), 16);
    for (int i = 0; i < cnt; ++i)
    {
        crypt_box.set_cipher(cipher.substr(i << 4, 1 << 4));
        crypt_box.decrypt();
        tmp = xor_vector(crypt_box.get_plain().c_str(), tmp.c_str());
        if (i != cnt - 1)
        {
            plain += tmp;
            tmp = cipher.substr(i << 4, 1 << 4);
        }
    }
    plain += TextPaddingMode::decrypt(tmp);
}
template <class TextPaddingMode>
void AES256_CBC<TextPaddingMode>::generate_IV()
{
    srand(time(NULL));
    for(int i=0;i<16;++i)
        IV[i]=rand()^rand()^rand();
}
#endif