#include <iostream>
#include <fstream>
#include <string>
#include <cstring>
#include <cryptopp/aes.h>
#include <cryptopp/modes.h>
#include <cryptopp/filters.h>
#include <cryptopp/sha.h>
#include <cryptopp/files.h>

using namespace CryptoPP;

void deriveKeyIV(const std::string& password, byte* key, byte* iv) {
    SHA256 hash;
    byte digest[SHA256::DIGESTSIZE];
    hash.CalculateDigest(digest, (const byte*)password.data(), password.size());
    memcpy(key, digest, AES::MAX_KEYLENGTH);
    memcpy(iv, digest + 16, AES::BLOCKSIZE);
}

void printHelp(const char* prog) {
    std::cout << "Использование:\n"
              << "  " << prog << " -e -i <вход> -o <выход> [-p <пароль>]\n"
              << "  " << prog << " -d -i <вход> -o <выход> [-p <пароль>]\n\n"
              << "Опции:\n"
              << "  -e, --encrypt   Режим шифрования\n"
              << "  -d, --decrypt   Режим расшифрования\n"
              << "  -i, --input     Входной файл\n"
              << "  -o, --output    Выходной файл\n"
              << "  -p, --password  Пароль\n"
              << "  -h, --help      Показать эту справку\n";
}

int main(int argc, char* argv[]) {
    std::string mode, infile, outfile, password;

    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];
        if (arg == "-h" || arg == "--help") { printHelp(argv[0]); return 0; }
        else if (arg == "-e" || arg == "--encrypt") mode = "enc";
        else if (arg == "-d" || arg == "--decrypt") mode = "dec";
        else if ((arg == "-i" || arg == "--input") && i + 1 < argc) infile = argv[++i];
        else if ((arg == "-o" || arg == "--output") && i + 1 < argc) outfile = argv[++i];
        else if ((arg == "-p" || arg == "--password") && i + 1 < argc) password = argv[++i];
        else { printHelp(argv[0]); return 1; }
    }

    if (mode.empty() || infile.empty() || outfile.empty() || password.empty()) {
        printHelp(argv[0]); return 1;
    }

    byte key[AES::MAX_KEYLENGTH];
    byte iv[AES::BLOCKSIZE];
    deriveKeyIV(password, key, iv);

    try {
        if (mode == "enc") {
            CBC_Mode<AES>::Encryption enc;
            enc.SetKeyWithIV(key, sizeof(key), iv);
            FileSource fs(infile.c_str(), true, new StreamTransformationFilter(enc, new FileSink(outfile.c_str())));
            std::cout << "Файл '" << infile << "' успешно зашифрован в '" << outfile << "'\n";
        } else {
            CBC_Mode<AES>::Decryption dec;
            dec.SetKeyWithIV(key, sizeof(key), iv);
            FileSource fs(infile.c_str(), true, new StreamTransformationFilter(dec, new FileSink(outfile.c_str())));
            std::cout << "Файл '" << infile << "' успешно расшифрован в '" << outfile << "'\n";
        }
    } catch (const Exception& e) {
        std::cerr << "Ошибка (неверный пароль или повреждённый файл): " << e.what() << std::endl;
        return 1;
    }
    return 0;
}
