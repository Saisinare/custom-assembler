#include "linker.h"

Result<void, Error> Linker::load_object_files(const std::vector<std::string>& filenames) {
    // TODO: Implement object file loading
    return Result<void, Error>(Error{"Linker", 0, "Not implemented"});
}

Result<void, Error> Linker::link(const std::string& output_filename) {
    // TODO: Implement linking
    return Result<void, Error>(Error{"Linker", 0, "Not implemented"});
}
