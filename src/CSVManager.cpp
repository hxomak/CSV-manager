#include "../include/CSVManager.hpp"

namespace csv {

    CSVManager::CSVManager() noexcept {
        this->lineN = 0;
        this->elemN = 0;
    }

    CSVManager::~CSVManager() noexcept {
        if (file.is_open()) {
            file.close();
        }
    }

    CSVManager::CSVManager(const std::string &filename) {
        this->file.open(filename);
        if (!this->file.is_open()) {
            throw std::runtime_error("CSVManager::CSVManager(): cannot open file " + filename);
        }
        this->lineN = 0;
        this->elemN = 0;
    }

    std::size_t CSVManager::AddLine() {
        if (!this->file.is_open()) {
            throw std::runtime_error("CSVManager::AddLine(): cannot add line to unexistent file");
        }
        if (this->lineN != 0) {
            file << '\n';
            if (!file.good()) {
                file.clear();
                throw std::runtime_error("CSVManager::AddLine(): cannot add line to file, error happened");
            }
        }
        ++this->lineN;
        this->elemN = 0;
        return this->lineN;
    }

    void CSVManager::AddElem(const std::string &elem) {
        if (!this->file.is_open()) {
            throw std::runtime_error("CSVManager::AddElem(): cannot add elem to unexistent file");
        }
        if (this->lineN == 0) {
            this->AddLine();
            file << elem;
            if (!file.good()) {
                this->lineN = 0;
                file.clear();
                throw std::runtime_error("CSVManager::AddElem(): cannot add elem to file, error happened");
            }
        } else {
            if (this->elemN == 0) {
                file << elem;
            } else {
                file << '|' << elem;
            }
            if (!file.good()) {
                file.clear();
                throw std::runtime_error("CSVManager::AddElem(): cannot add elem to file, error happened");
            }
        }
        ++this->elemN;
    }

} // namespace csv
