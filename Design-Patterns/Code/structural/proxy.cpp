#include "demo_utils.h"
#include <iostream>
#include <memory>
#include <string>

namespace structural::proxy {

class Image {
public:
    virtual ~Image() = default;
    virtual void display() = 0;
};

class RealImage : public Image {
public:
    explicit RealImage(std::string filename) : filename_(std::move(filename)) {
        loadFromDisk();
    }

    void display() override {
        std::cout << "Display " << filename_ << '\n';
    }

private:
    void loadFromDisk() {
        std::cout << "Loading heavy image: " << filename_ << '\n';
    }

    std::string filename_;
};

class ImageProxy : public Image {
public:
    explicit ImageProxy(std::string filename) : filename_(std::move(filename)) {}

    void display() override {
        if (!real_) {
            real_ = std::make_unique<RealImage>(filename_);
        }
        real_->display();
    }

private:
    std::string filename_;
    std::unique_ptr<RealImage> real_;
};

void run() {
    demo::section("Proxy");
    ImageProxy proxy("photo.png");
    std::cout << "Proxy created, image not loaded yet\n";
    proxy.display();
    proxy.display();
}

}  // namespace structural::proxy
