#include <iostream>
#include <string>
#include <memory>

class EncryptionStrategy {
public:
    virtual ~EncryptionStrategy() = default;
    virtual std::string encrypt(const std::string& data) = 0;
};

class AESEncryption : public EncryptionStrategy {
public:
    std::string encrypt(const std::string& data) override {
        return "AES(" + data + ")";
    }
};

class RSACryptography : public EncryptionStrategy {
public:
    std::string encrypt(const std::string& data) override {
        return "RSA(" + data + ")";
    }
};

class DataEncryptor {
private:
    std::unique_ptr<EncryptionStrategy> strategy;
public:
    void setStrategy(std::unique_ptr<EncryptionStrategy> s) {
        strategy = std::move(s);
    }
    std::string encrypt(const std::string& data) {
        return strategy->encrypt(data);
    }
};

void StrategyDemo() {
    DataEncryptor encryptor;

    encryptor.setStrategy(std::make_unique<AESEncryption>());
    std::cout << "AES: " << encryptor.encrypt("Секрет") << std::endl;

    encryptor.setStrategy(std::make_unique<RSACryptography>());
    std::cout << "RSA: " << encryptor.encrypt("Секрет") << std::endl;
}
