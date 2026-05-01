#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>

namespace fs = std::filesystem;

int main() {
    // --- Path construction and manipulation ---
    fs::path p = "/tmp/cpp_study_fs";
    p /= "subdir";       // operator/ appends components
    p /= "file.txt";

    std::cout << "path:      " << p << "\n";
    std::cout << "parent:    " << p.parent_path() << "\n";
    std::cout << "filename:  " << p.filename() << "\n";
    std::cout << "stem:      " << p.stem() << "\n";
    std::cout << "extension: " << p.extension() << "\n";

    // --- Create directories ---
    fs::create_directories(p.parent_path());

    // --- Write a file ---
    {
        std::ofstream f{p};
        f << "hello from filesystem\n";
    }

    // --- Query ---
    std::cout << "exists:    " << fs::exists(p) << "\n";
    std::cout << "is_regular:" << fs::is_regular_file(p) << "\n";
    std::cout << "file_size: " << fs::file_size(p) << " bytes\n";

    auto ftime = fs::last_write_time(p);
    std::cout << "last_write: " << ftime.time_since_epoch().count() << " (ticks)\n";

    // --- Copy and rename ---
    fs::path copy_path = p.parent_path() / "file_copy.txt";
    fs::copy_file(p, copy_path, fs::copy_options::overwrite_existing);
    std::cout << "copy exists: " << fs::exists(copy_path) << "\n";

    fs::path renamed = p.parent_path() / "renamed.txt";
    fs::rename(copy_path, renamed);
    std::cout << "renamed exists: " << fs::exists(renamed) << "\n";

    // --- Directory iteration ---
    std::cout << "directory contents:\n";
    for (const auto& entry : fs::directory_iterator(p.parent_path())) {
        std::cout << "  " << entry.path().filename()
                  << " (" << entry.file_size() << " B)\n";
    }

    // --- Recursive iteration ---
    // Create nested structure to demo
    fs::create_directories(p.parent_path() / "nested" / "deep");
    std::ofstream{p.parent_path() / "nested" / "a.txt"} << "a";
    std::ofstream{p.parent_path() / "nested" / "deep" / "b.txt"} << "b";

    std::cout << "recursive:\n";
    for (const auto& entry : fs::recursive_directory_iterator(p.parent_path())) {
        std::cout << "  " << fs::relative(entry.path(), p.parent_path()) << "\n";
    }

    // --- Cleanup ---
    fs::remove_all(p.parent_path());
    std::cout << "cleaned up: " << !fs::exists(p.parent_path()) << "\n";

    // --- Utility ---
    std::cout << "temp_dir:  " << fs::temp_directory_path() << "\n";
    std::cout << "current:   " << fs::current_path() << "\n";

    // Space info
    auto si = fs::space("/tmp");
    std::cout << "tmp free:  " << si.free / (1024*1024) << " MB\n";

    return 0;
}
