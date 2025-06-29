namespace FileUtils 
{

    bool checkDirectory();
    bool findTxtFiles();
    bool parseFile();
    bool parseFiles(const std::string& path, std::unordered_map<std::string, std::unordered_map<std::string, std::string>>& locales);
    
}