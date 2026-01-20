#include <filesystem>
#include <fstream>
#include <iostream>
#include <memory>

#include "ast.hpp"
#include "JackVMVisitor.hpp"

extern FILE *yyin;

extern int yyparse(std::unique_ptr<ClassAST> &ast);

int main(const int argc, const char *argv[]) {
    if (argc != 2) {
        std::cout << "Usage: " << argv[0] << " <src-path/src-dir>" << std::endl;
        return 1;
    }

    const std::filesystem::path inputPath = argv[1];

    std::vector<std::filesystem::path> srcFiles;
    if (std::filesystem::is_regular_file(inputPath)) {
        srcFiles = {inputPath};
    } else {
        for (const auto &entry: std::filesystem::directory_iterator(inputPath)) {
            if (entry.path().extension() == ".jack") {
                srcFiles.push_back(entry.path());
            }
        }
    }

    for (const auto &srcFile: srcFiles) {
        std::filesystem::path outputPath = srcFile;
        outputPath.replace_extension(".vm");

        auto ret = fopen_s(&yyin, srcFile.string().c_str(), "r");
        if (ret != 0) {
            std::cout << "Error opening file " << srcFile.string() << std::endl;
            return 1;
        }

        std::unique_ptr<ClassAST> ast;
        ret = yyparse(ast);
        if (ret != 0) {
            std::cout << "Error parsing file " << srcFile.string() << std::endl;
            return ret;
        }

        std::ofstream outFile(outputPath);
        if (!outFile.is_open()) {
            std::cout << "Error opening file " << outputPath << std::endl;
            return 1;
        }

        JackVMVisitor visitor(outFile);
        ast->accept(visitor);
    }

    return 0;
}
