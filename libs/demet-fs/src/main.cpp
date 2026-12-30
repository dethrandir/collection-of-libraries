/**
 * @file main.cpp
 * @brief Entry point for the demet-fs application.
 *
 * DemetFS is a program that packs small files into big chunks and one file for
 * faster I/O operations. Demet means "bundle" in Turkish, and pronounces as <<
 * "demet" >>.
 *
 * @author Bekir Efe Öztürk
 * @date 2025
 * @copyright Copyright (c) 2025
 */

#include <cstddef>
#include <exception>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <iterator>
#include <stdexcept>
#include <string>
#include <thread>
#include <vector>

/**
 * @brief Determines the system architecture.
 *
 * This function detects the architecture of the system it is running on
 * (32-bit, 64-bit, or unknown).
 *
 * @return int
 * - 0: 64-bit system
 * - 1: 32-bit system
 * - 2: Unknown architecture (neither 32-bit nor 64-bit)
 */
int GetSystemArch() {
#if defined(__x86_64__) || defined(_M_X64)
  return 0; // 64-bit
#elif defined(__i386__) || defined(_M_IX86)
  return 1; // 32-bit
#else
  return 2; // Unknown
#endif
}

/**
 * @brief Returns available threads of system.
 *
 * This function determines the number of available threads on the system.
 *
 * @return unsigned int
 *
 */
unsigned int GetThreadCount() {
  unsigned int t_count = std::thread::hardware_concurrency();
  if (t_count == 0) {
    std::cerr << "No processor detected!" << std::endl;
    return 0;
  }

  return (t_count >= 4) ? t_count - 2 : 1; // leave 2 threads for system
}

#pragma pack(push, 1)
struct FileMetadata {
  // Implement later
};

struct File {
  std::filesystem::path path;
  std::filesystem::path rel_path;
  size_t index;
  size_t byte_offset;
  FileMetadata metadata;
};

struct DataSection {
  std::vector<std::byte> bytes;
};

struct FileEntry {
  File file;
  char entry_separator = '*';
};

struct Metadata {
  static constexpr char magic[5] = {'D', 'M', 'T', 'F', 'S'};
  size_t data_section_offset;
  size_t file_count = 0;
  size_t total_size = 0;
  std::vector<FileEntry> files;
  static constexpr char meta_end_point_magic[4] = {'E', 'N', 'D', 'M'};

  size_t calculate_metadata_size() const {
    size_t size = 0;

    // magic: 5 byte
    size += 5;

    size += sizeof(size_t);

    size += sizeof(size_t);

    size += sizeof(size_t);

    size += 3 * sizeof(size_t);

    // meta_end_point_magic: 4 byte
    size += 4;

    return size;
  }

  void calculate_and_set_offset() {
    data_section_offset = calculate_metadata_size();
  }
};
#pragma pack(pop)

std::vector<File> GetFilesFromDirectory(const std::filesystem::path &directory,
                                        size_t &total_files,
                                        size_t &total_size) {
  std::vector<File> files;
  size_t index = 0, byte_offset = 0;
  try {

    for (const auto &entry :
         std::filesystem::recursive_directory_iterator(directory)) {
      if (!entry.is_regular_file())
        continue;

      files.push_back(File{entry.path(),
                           std::filesystem::relative(entry.path(), directory),
                           index, byte_offset, FileMetadata{}});
      index++;
      byte_offset += entry.file_size();
    }
  } catch (const std::exception &e) {
    std::cerr << e.what() << std::endl;
  }

  total_size = byte_offset;
  return files;
}

std::vector<File> GetFilesFromDirectory(const std::string &directory,
                                        size_t &total_files,
                                        size_t &total_size) {
  return GetFilesFromDirectory(std::filesystem::path(directory), total_files,
                               total_size);
}

std::vector<std::byte> GetFileBytes(const File &file) {
  try {
    std::ifstream reader;
    reader.open(file.path.string(), std::ios::binary);
    if (reader.fail()) {
      throw std::runtime_error("Something went wrong while reading file.");
    }
    std::vector<std::byte> bytes;
    bytes.reserve(std::filesystem::file_size(file.path));
    while (!reader.eof()) {
      unsigned char byte;
      reader >> byte;
      if (reader.fail()) {
        throw std::runtime_error("Something went wrong while reading file.");
        break;
      }
      bytes.emplace_back(static_cast<std::byte>(byte));
    }

    return bytes;

  } catch (const std::exception &e) {
    std::cerr << e.what() << std::endl;
    return {};
  }
}

std::vector<std::byte> GetFileBytes(const std::vector<File> &files) {
  std::vector<std::byte> bytes;
  try {

    for (const auto &file : files) {
      auto new_bytes = GetFileBytes(file);
      bytes.insert(std::end(bytes), std::begin(new_bytes), std::end(new_bytes));
    }
  } catch (const std::exception &e) {
    std::cerr << e.what() << std::endl;
  }

  return bytes;
}

int main(int argc, char **argv) {

  if (argc != 2) {
    std::cerr << "Usage: ./demet-fs <directory>" << std::endl;
    return 1;
  }

  if (GetSystemArch() != 0) {
    std::cerr << "Unsupported system!" << std::endl;
    return 1;
  }

  std::filesystem::path directory = argv[1];

  if (!(std::filesystem::exists(directory) &&
        std::filesystem::is_directory(directory))) {
    std::cerr << "Provided directory is not exist or not a directory!"
              << std::endl;
    return 1;
  }

  size_t total_files = 0;
  size_t total_size = 0;
  std::vector<File> files =
      GetFilesFromDirectory(directory, total_files, total_size);

  Metadata metadata;
  metadata.file_count = total_files;
  metadata.total_size = total_size;

  metadata.files = ([](std::vector<File> files) {
    std::vector<FileEntry> entries;
    entries.reserve(files.size());
    for (auto &file : files) {
      entries.emplace_back(FileEntry{file});
    }
    return entries;
  }(files));

  DataSection datasection = {GetFileBytes(files)};

  return 0;
}