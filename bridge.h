#pragma once
#include <iostream>
#include <string>

class EncryptionImpl {
public:
    virtual ~EncryptionImpl() = default;
    virtual std::string encrypt(const std::string& data) = 0;
};

class AESImpl : public EncryptionImpl {
public:
    std::string encrypt(const std::string& data) override {
        return "AES(" + data + ")";
    }
};

class RSAImpl : public EncryptionImpl {
public:
    std::string encrypt(const std::string& data) override {
        return "RSA(" + data + ")";
    }
};

class EncryptionServiceBridge {
protected:
    EncryptionImpl* impl;
public:
    EncryptionServiceBridge(EncryptionImpl* i) : impl(i) {}
    virtual ~EncryptionServiceBridge() = default;
    virtual std::string encryptData(const std::string& data) = 0;
};

class SecureStorage : public EncryptionServiceBridge {
public:
    SecureStorage(EncryptionImpl* i) : EncryptionServiceBridge(i) {}
    std::string encryptData(const std::string& data) override {
        return "Хранилище: " + impl->encrypt(data);
    }
};

void BridgeDemo() {
    EncryptionImpl* aes = new AESImpl();
    EncryptionImpl* rsa = new RSAImpl();

    SecureStorage storageAes(aes);
    SecureStorage storageRsa(rsa);

    std::cout << storageAes.encryptData("Секретные данные") << std::endl;
    std::cout << storageRsa.encryptData("Секретные данные") << std::endl;

    delete aes;
    delete rsa;
}