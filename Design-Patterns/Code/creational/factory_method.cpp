#include "demo_utils.h"
#include <iostream>
#include <memory>
#include <string>

namespace creational::factory_method {

class Document {
public:
    virtual ~Document() = default;
    virtual void open() const = 0;
};

class PdfDocument : public Document {
public:
    void open() const override { std::cout << "Open PDF document\n"; }
};

class WordDocument : public Document {
public:
    void open() const override { std::cout << "Open Word document\n"; }
};

class Application {
public:
    virtual ~Application() = default;
    void newDocument() {
        doc_ = createDocument();
        doc_->open();
    }

protected:
    virtual std::unique_ptr<Document> createDocument() = 0;

private:
    std::unique_ptr<Document> doc_;
};

class PdfApp : public Application {
protected:
    std::unique_ptr<Document> createDocument() override {
        return std::make_unique<PdfDocument>();
    }
};

class WordApp : public Application {
protected:
    std::unique_ptr<Document> createDocument() override {
        return std::make_unique<WordDocument>();
    }
};

void run() {
    demo::section("Factory Method");
    PdfApp pdfApp;
    pdfApp.newDocument();
    WordApp wordApp;
    wordApp.newDocument();
}

}  // namespace creational::factory_method
