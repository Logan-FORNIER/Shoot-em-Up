#pragma once
#include <istream>
#include <stdexcept>
#include <string>
#include <vector>

class Level
{
private:
    std::vector<std::string> m_rows;

public:
    explicit Level(std::istream& input)
    {
        for (std::string row; std::getline(input, row);) {
            if (!row.empty() && row.back() == '\r') {
                row.pop_back();
            }
            if (row.empty() || row.find_first_not_of("-#XYZB") != std::string::npos ||
                (!m_rows.empty() && row.size() != m_rows.front().size())) {
                throw std::invalid_argument("Invalid level row");
            }
            m_rows.push_back(row);
        }
        if (m_rows.empty() || input.bad() || !input.eof()) {
            throw std::invalid_argument("Unreadable level");
        }
    }

    std::size_t Rows() const { return m_rows.size(); }
    std::size_t Columns() const { return m_rows.front().size(); }
    char Cell(std::size_t row, std::size_t column) const { return m_rows[row][column]; }
};
