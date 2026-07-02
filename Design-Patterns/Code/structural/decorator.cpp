#include "demo_utils.h"
#include <iostream>
#include <memory>
#include <string>

namespace structural::decorator {

class DataSource {
public:
    virtual ~DataSource() = default;
    virtual void writeData(const std::string& data) = 0;
    virtual std::string readData() = 0;
};

class FileDataSource : public DataSource {
public:
    explicit FileDataSource(std::string path) : path_(std::move(path)) {}

    void writeData(const std::string& data) override {
        content_ = data;
        std::cout << "Write to file " << path_ << '\n';
    }

    std::string readData() override {
        std::cout << "Read from file " << path_ << '\n';
        return content_;
    }

private:
    std::string path_;
    std::string content_;
};

class EncryptionDecorator : public DataSource {
public:
    explicit EncryptionDecorator(std::unique_ptr<DataSource> inner)
        : inner_(std::move(inner)) {}

    void writeData(const std::string& data) override {
        inner_->writeData("[encrypted]" + data);
    }

    std::string readData() override {
        auto raw = inner_->readData();
        if (raw.rfind("[encrypted]", 0) == 0) {
            return raw.substr(13);
        }
        return raw;
    }

private:
    std::unique_ptr<DataSource> inner_;
};

void run() {
    demo::section("Decorator");
    auto source = std::make_unique<FileDataSource>("data.txt");
    auto encrypted = std::make_unique<EncryptionDecorator>(std::move(source));
    encrypted->writeData("secret");
    std::cout << "Decrypted: " << encrypted->readData() << '\n';
}

}  // namespace structural::decorator
