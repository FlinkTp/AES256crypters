#include <iostream>
#include <iomanip>
#include <vector>
#include "aes256.hpp"

// Helper to print bytes
void print_hex(const std::string& label, const std::string& data) {
    std::cout << label << ": ";
    for (unsigned char c : data) {
        std::cout << std::hex << std::setw(2) << std::setfill('0') << (int)c << " ";
    }
    std::cout << std::dec << std::endl;
}

int main() {
    Block_AES256 aes;
    
    // Test Vector 2: Std Vector
    std::cout << "\nTesting AES-256 with Std Vector..." << std::endl;
    
    std::string key(32, 0);
    std::string plain(16, 0);
    std::string cipher;

    // Key: 00 01 ... 1F
    for (int i=0; i<32; ++i) key[i] = (char)i;
    // Plain: 00 11 22 ... FF
    for (int i=0; i<16; ++i) plain[i] = (char)((i << 4) | i);
    
    aes.set_key(key);
    aes.set_plain(plain);
    aes.encrypt();
    cipher = aes.get_cipher();
    print_hex("Cipher", cipher);
    // Expected: 8e a2 b7 ca 51 67 45 bf ea fc 49 90 4b 49 60 89
    
    // Test Decrypt
    aes.set_cipher(cipher);
    aes.decrypt();
    std::string decrypted_plain = aes.get_plain();
    print_hex("Decrypted", decrypted_plain);
    
    if (decrypted_plain == plain) {
        std::cout << "Decryption matches plaintext." << std::endl;
    } else {
        std::cout << "Decryption FAILED." << std::endl;
    }

    return 0;
}
