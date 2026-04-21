#ifndef HELIOS_LINKER_H
#define HELIOS_LINKER_H

#include "common.h"
#include <vector>
#include <string>

class Linker {
public:
    Result<void, Error> load_object_files(const std::vector<std::string>& filenames);
    Result<void, Error> link(const std::string& output_filename);

private:
    std::vector<ObjectFile> objects_;
};

#endif // HELIOS_LINKER_H
