#ifndef CSVMANAGER_HEADER
#define CSVMANAGER_HEADER

#include <fstream>
#include <string>

namespace csv {

    class CSVManager {
        std::fstream file;
        std::size_t lineN;
        std::size_t elemN;
    public:
        CSVManager() noexcept;

        CSVManager(const CSVManager&) = delete;

        CSVManager(CSVManager&&) = delete;

        CSVManager& operator=(const CSVManager&) = delete;

        CSVManager& operator=(CSVManager&&) = delete;

        ~CSVManager() noexcept;

        explicit CSVManager(const std::string &filename);

        std::size_t AddLine();

        void AddElem(const std::string &elem);
    };

} // namespace csv

#endif // CSVMANAGER_HEADER
