#include <iostream>
#include <string>
#include <cryptopp/sha.h>
#include <cryptopp/hex.h>
#include <cryptopp/files.h>

using namespace CryptoPP;

int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cerr << "Использование: " << argv[0] << " <файл>\n";
        return 1;
    }

    try {
        SHA256 hash;
        std::string digest;

        FileSource fs(argv[1], true,
            new HashFilter(hash,
                new HexEncoder(
                    new StringSink(digest) // по умолчанию выводит заглавные буквы
                )
            )
        );

        std::cout << "SHA-256 хэш файла '" << argv[1] << "':\n" << digest << std::endl;
    } catch (const Exception& e) {
        std::cerr << "Ошибка: " << e.what() << std::endl;
        return 1;
    }
    return 0;
}
