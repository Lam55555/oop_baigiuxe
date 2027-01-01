#include "LuuTruFile.h"

#include <algorithm>
#include <cctype>
#include <cmath>
#include <fstream>
#include <iomanip>
#include <limits>
#include <sstream>
#include <string>
#include <unordered_set>
#include <utility>

namespace {

void datLoi(std::string* loi, const std::string& noiDung) {
    if (loi != nullptr) {
        *loi = noiDung;
    }
}

std::string trim(const std::string& s) {
    const std::string khoangTrang = " \t\r\n";
    const std::size_t dau = s.find_first_not_of(khoangTrang);
    if (dau == std::string::npos) return {};
    const std::size_t cuoi = s.find_last_not_of(khoangTrang);
    return s.substr(dau, cuoi - dau + 1);
}

// Ma ve duoc chuan hoa giong cach dinhDangBS() cua Nguyen:
// viet hoa va bo tat ca khoang trang (VD: "ve 1" -> "VE1").
std::string chuanHoaMaVe(const std::string& value) {
    std::string result;
    result.reserve(value.size());
    for (unsigned char ch : value) {
        if (!std::isspace(ch)) {
            result.push_back(static_cast<char>(std::toupper(ch)));
        }
    }
    return result;
}

std::string lower(std::string s) {
    std::transform(s.begin(), s.end(), s.begin(), [](unsigned char c) {
        if (c >= 'A' && c <= 'Z') return static_cast<char>(c - 'A' + 'a');
        return static_cast<char>(c);
    });
    return s;
}

char delimiterFor(const std::string& path) {
    const std::size_t dot = path.find_last_of('.');
    if (dot == std::string::npos) return '\0';
    const std::string ext = lower(path.substr(dot));
    if (ext == ".csv") return ',';
    if (ext == ".txt") return '|';
    return '\0';
}

bool parseDelimitedLine(const std::string& line,
                        char delimiter,
                        std::vector<std::string>& fields,
                        std::string& error) {
    fields.clear();
    std::string field;
    bool inQuotes = false;
    bool quoteClosed = false;

    for (std::size_t i = 0; i < line.size(); ++i) {
        const char c = line[i];
        if (inQuotes) {
            if (c == '"') {
                if (i + 1 < line.size() && line[i + 1] == '"') {
                    field.push_back('"');
                    ++i;
                } else {
                    inQuotes = false;
                    quoteClosed = true;
                }
            } else {
                field.push_back(c);
            }
            continue;
        }

        if (quoteClosed) {
            if (c == delimiter) {
                fields.push_back(trim(field));
                field.clear();
                quoteClosed = false;
            } else if (c != ' ' && c != '\t' && c != '\r') {
                error = "Co ky tu nam sau dau dong ngoac kep";
                return false;
            }
            continue;
        }

        if (c == delimiter) {
            fields.push_back(trim(field));
            field.clear();
        } else if (c == '"') {
            if (!trim(field).empty()) {
                error = "Dau ngoac kep khong dung vi tri";
                return false;
            }
            field.clear();
            inQuotes = true;
        } else {
            field.push_back(c);
        }
    }

    if (inQuotes) {
        error = "Thieu dau dong ngoac kep";
        return false;
    }
    fields.push_back(trim(field));
    return true;
}

std::string quoteField(const std::string& value, char delimiter) {
    const bool needQuotes = value.find(delimiter) != std::string::npos ||
                            value.find('"') != std::string::npos ||
                            value.find('\n') != std::string::npos ||
                            value.find('\r') != std::string::npos;
    if (!needQuotes) return value;

    std::string out = "\"";
    for (char c : value) {
        if (c == '"') out += "\"\"";
        else out.push_back(c);
    }
    out.push_back('"');
    return out;
}

std::string canonicalType(const std::string& type) {
    const std::string value = lower(trim(type));
    if (value == "xe dap" || value == "xedap") return "Xe dap";
    if (value == "xe may" || value == "xemay") return "Xe may";
    if (value == "o to" || value == "oto" || value == "xe hoi") return "O to";
    return {};
}

bool parseBool(const std::string& value, bool& result) {
    const std::string v = lower(trim(value));
    if (v == "1" || v == "true" || v == "dang gui") {
        result = true;
        return true;
    }
    if (v == "0" || v == "false" || v == "da ra") {
        result = false;
        return true;
    }
    return false;
}

bool parseFee(const std::string& value, double& fee) {
    const std::string v = trim(value);
    if (v.empty()) return false;
    std::istringstream input(v);
    input.imbue(std::locale::classic());
    input >> fee;
    if (!input || !input.eof()) return false;
    return std::isfinite(fee) && fee >= 0.0;
}

bool validateRecord(BanGhiVe& record,
                    std::unordered_set<std::string>& ids,
                    std::string& error) {
    record.maVe = chuanHoaMaVe(trim(record.maVe));
    record.bienSo = trim(record.bienSo);
    record.loaiXe = canonicalType(record.loaiXe);
    record.thoiGianVao = trim(record.thoiGianVao);
    record.thoiGianRa = trim(record.thoiGianRa);

    if (record.maVe.empty()) {
        error = "Ma ve khong duoc rong";
        return false;
    }
    if (!ids.insert(record.maVe).second) {
        error = "Ma ve bi trung: " + record.maVe;
        return false;
    }
    if (record.bienSo.empty()) {
        error = "Bien so/ma tam khong duoc rong (ve " + record.maVe + ")";
        return false;
    }
    if (record.loaiXe.empty()) {
        error = "Loai xe khong hop le (ve " + record.maVe + ")";
        return false;
    }
    if (record.thoiGianVao.empty()) {
        error = "Thoi gian vao khong duoc rong (ve " + record.maVe + ")";
        return false;
    }
    if (!std::isfinite(record.phiGui) || record.phiGui < 0.0) {
        error = "Phi gui phai la so huu han va >= 0 (ve " + record.maVe + ")";
        return false;
    }
    if (record.dangGui) {
        if (!record.thoiGianRa.empty()) {
            error = "Ve dang gui khong duoc co thoi gian ra (ve " + record.maVe + ")";
            return false;
        }
        if (std::fabs(record.phiGui) > 1e-9) {
            error = "Ve dang gui phai co phi gui bang 0 (ve " + record.maVe + ")";
            return false;
        }
    } else if (record.thoiGianRa.empty()) {
        error = "Ve da ra phai co thoi gian ra (ve " + record.maVe + ")";
        return false;
    }
    return true;
}

const std::vector<std::string> HEADER = {
    "maVe", "bienSo", "loaiXe", "thoiGianVao", "thoiGianRa", "phiGui", "dangGui"
};

} // namespace

bool LuuTruFile::dinhDangHoTro(const std::string& duongDan) {
    return delimiterFor(duongDan) != '\0';
}

bool LuuTruFile::docFile(const std::string& duongDan,
                         std::vector<BanGhiVe>& ketQua,
                         std::string* loi) {
    const char delimiter = delimiterFor(duongDan);
    if (delimiter == '\0') {
        datLoi(loi, "Chi ho tro file .txt va .csv");
        return false;
    }

    std::ifstream file(duongDan, std::ios::binary);
    if (!file.is_open()) {
        datLoi(loi, "Khong mo duoc file: " + duongDan);
        return false;
    }

    std::string line;
    if (!std::getline(file, line)) {
        datLoi(loi, "File rong hoac thieu dong tieu de");
        return false;
    }
    if (line.size() >= 3 &&
        static_cast<unsigned char>(line[0]) == 0xEF &&
        static_cast<unsigned char>(line[1]) == 0xBB &&
        static_cast<unsigned char>(line[2]) == 0xBF) {
        line.erase(0, 3); // Bo UTF-8 BOM neu co.
    }

    std::vector<std::string> header;
    std::string parseError;
    if (!parseDelimitedLine(line, delimiter, header, parseError) || header != HEADER) {
        datLoi(loi, "Dong tieu de khong dung dinh dang" +
                    (parseError.empty() ? std::string() : ": " + parseError));
        return false;
    }

    std::vector<BanGhiVe> temp;
    std::unordered_set<std::string> ids;
    std::size_t lineNumber = 1;
    while (std::getline(file, line)) {
        ++lineNumber;
        if (trim(line).empty()) continue;

        std::vector<std::string> fields;
        if (!parseDelimitedLine(line, delimiter, fields, parseError)) {
            datLoi(loi, "Dong " + std::to_string(lineNumber) + ": " + parseError);
            return false;
        }
        if (fields.size() != HEADER.size()) {
            datLoi(loi, "Dong " + std::to_string(lineNumber) +
                        ": can 7 cot, nhan duoc " + std::to_string(fields.size()));
            return false;
        }

        BanGhiVe record;
        record.maVe = fields[0];
        record.bienSo = fields[1];
        record.loaiXe = fields[2];
        record.thoiGianVao = fields[3];
        record.thoiGianRa = fields[4];
        if (!parseFee(fields[5], record.phiGui)) {
            datLoi(loi, "Dong " + std::to_string(lineNumber) + ": phi gui khong hop le");
            return false;
        }
        if (!parseBool(fields[6], record.dangGui)) {
            datLoi(loi, "Dong " + std::to_string(lineNumber) + ": trang thai khong hop le");
            return false;
        }
        std::string validationError;
        if (!validateRecord(record, ids, validationError)) {
            datLoi(loi, "Dong " + std::to_string(lineNumber) + ": " + validationError);
            return false;
        }
        temp.push_back(std::move(record));
    }

    if (file.bad()) {
        datLoi(loi, "Co loi khi doc file");
        return false;
    }

    ketQua.swap(temp); // Chi thay du lieu dau ra neu toan bo file hop le.
    datLoi(loi, "");
    return true;
}

bool LuuTruFile::ghiFile(const std::string& duongDan,
                         const std::vector<BanGhiVe>& duLieu,
                         std::string* loi) {
    const char delimiter = delimiterFor(duongDan);
    if (delimiter == '\0') {
        datLoi(loi, "Chi ho tro file .txt va .csv");
        return false;
    }

    std::vector<BanGhiVe> validated = duLieu;
    std::unordered_set<std::string> ids;
    for (std::size_t i = 0; i < validated.size(); ++i) {
        std::string validationError;
        if (!validateRecord(validated[i], ids, validationError)) {
            datLoi(loi, "Ban ghi thu " + std::to_string(i + 1) + ": " + validationError);
            return false;
        }
    }

    std::ofstream file(duongDan, std::ios::binary | std::ios::trunc);
    if (!file.is_open()) {
        datLoi(loi, "Khong tao/mo duoc file: " + duongDan);
        return false;
    }

    for (std::size_t i = 0; i < HEADER.size(); ++i) {
        if (i != 0) file << delimiter;
        file << HEADER[i];
    }
    file << '\n';

    file << std::setprecision(std::numeric_limits<double>::max_digits10);
    for (const BanGhiVe& record : validated) {
        const std::string fields[] = {
            record.maVe,
            record.bienSo,
            record.loaiXe,
            record.thoiGianVao,
            record.thoiGianRa,
            [&record]() {
                std::ostringstream out;
                out.imbue(std::locale::classic());
                out << std::setprecision(std::numeric_limits<double>::max_digits10)
                    << record.phiGui;
                return out.str();
            }(),
            record.dangGui ? "1" : "0"
        };
        for (std::size_t i = 0; i < 7; ++i) {
            if (i != 0) file << delimiter;
            file << quoteField(fields[i], delimiter);
        }
        file << '\n';
    }

    file.flush();
    if (!file.good()) {
        datLoi(loi, "Khong ghi day du du lieu ra file");
        return false;
    }
    datLoi(loi, "");
    return true;
}
