#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>

int main() {
    // --- Formatting ---
    double pi = 3.14159265358979;

    std::cout << std::fixed      << std::setprecision(4) << pi << "\n";
    std::cout << std::scientific << std::setprecision(4) << pi << "\n";
    std::cout << std::defaultfloat                       << pi << "\n";

    // Width, fill, alignment
    std::cout << std::setw(10) << std::right << "right" << "\n";
    std::cout << std::setw(10) << std::left  << "left"  << "\n";
    std::cout << std::setw(10) << std::setfill('0') << 42 << "\n";
    std::cout << std::setfill(' ');  // reset fill

    // Integer bases
    std::cout << std::hex << std::showbase << 255 << "\n";
    std::cout << std::oct                  << 255 << "\n";
    std::cout << std::dec                        << "\n";

    // Boolean text
    std::cout << std::boolalpha << true << " " << false << "\n";
    std::cout << std::noboolalpha;

    // --- String streams ---
    std::ostringstream oss;
    oss << "x=" << std::setw(6) << std::fixed << std::setprecision(2) << pi;
    std::string s = oss.str();
    std::cout << s << "\n";

    std::istringstream iss{"10 20 30 40 50"};
    int n;
    int sum = 0;
    while (iss >> n) sum += n;
    std::cout << "sum = " << sum << "\n";

    // --- File I/O ---
    const char* filename = "/tmp/cpp_study_io_test.txt";

    {
        std::ofstream out{filename};
        out << "line 1\nline 2\nline 3\n";
        out << std::setprecision(6) << std::fixed << pi << "\n";
    }  // file closed here (RAII)

    {
        std::ifstream in{filename};
        if (!in) { std::cerr << "failed to open file\n"; return 1; }

        std::string line;
        while (std::getline(in, line))
            std::cout << "read: " << line << "\n";
    }

    // Read entire file into string
    {
        std::ifstream in{filename};
        std::ostringstream buf;
        buf << in.rdbuf();
        std::cout << "full file:\n" << buf.str();
    }

    // Binary I/O
    {
        std::ofstream out{"/tmp/bin_test.bin", std::ios::binary};
        int arr[]{1, 2, 3, 4, 5};
        out.write(reinterpret_cast<const char*>(arr), sizeof(arr));
    }
    {
        std::ifstream in{"/tmp/bin_test.bin", std::ios::binary};
        int arr[5]{};
        in.read(reinterpret_cast<char*>(arr), sizeof(arr));
        std::cout << "binary read: ";
        for (int x : arr) std::cout << x << " ";
        std::cout << "\n";
    }

    return 0;
}
