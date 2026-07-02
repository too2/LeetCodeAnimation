#include "demo_utils.h"
#include <iostream>

namespace behavioral::template_method {

class DataMiner {
public:
    void run() {
        openSource();
        extractData();
        parseData();
        closeSource();
    }

    virtual ~DataMiner() = default;

protected:
    virtual void openSource() = 0;
    virtual void closeSource() = 0;

    void extractData() { std::cout << "Extract data\n"; }
    void parseData() { std::cout << "Parse data\n"; }
};

class PDFMiner : public DataMiner {
protected:
    void openSource() override { std::cout << "Open PDF file\n"; }
    void closeSource() override { std::cout << "Close PDF file\n"; }
};

class JSONMiner : public DataMiner {
protected:
    void openSource() override { std::cout << "Open JSON file\n"; }
    void closeSource() override { std::cout << "Close JSON file\n"; }
};

void run() {
    demo::section("Template Method");
    PDFMiner pdf;
    pdf.run();
    JSONMiner json;
    json.run();
}

}  // namespace behavioral::template_method
