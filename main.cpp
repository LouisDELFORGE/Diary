#include <iostream>
#include <fstream>
#include <vector>
#include <filesystem>
#include <chrono>
#include <map>
#include <functional>

int exitSave(bool &loop)
{
    loop = false;
    return 0;
}

int fileVector(std::vector<std::filesystem::__cxx11::directory_entry> &files)
{
    int i = 0;
    for (const auto file: std::filesystem::directory_iterator{"./texts"})
    {
        files.push_back(file);
        std::string fileName;
        fileName = std::filesystem::path(file.path()).filename();
        std::cout << "[" << i++ << "] " << fileName << std::endl;
    }
    return 0;
}

int handler(std::string action)
{
    bool loop = false;
    std::unordered_map<std::string,std::function<void()>> shortcuts;

    shortcuts = {
        {":exit",[&loop](){
            exitSave(loop);
        }}
    };

    std::vector<std::filesystem::__cxx11::directory_entry> files;
    if (action == "READ")
    {
        std::cout << "Which file do you want to open? :\n" << std::endl;

        fileVector(files);

        char Selection;
        int fileVectorSize;
        fileVectorSize = files.size();

        std::cin >> Selection;
        Selection -= 48;
        std::system("clear");
        if (Selection >= 0 && Selection <= fileVectorSize - 1)
        {
            std::filesystem::path filePath = files[Selection];
            std::ifstream file(filePath);
            std::string text;
            std::getline(file,text,'\n');
            std::time_t timeT;
            timeT = std::chrono::system_clock::to_time_t(std::chrono::system_clock::now());
            std::cout << std::put_time(std::localtime(&timeT),"%D %H:%OM \n") << std::endl;
            std::cout << text << std::endl;
        }else
        {
            std::cout << "Doesn't exist \n";
        }
    }
    else if (action == "WRITE")
    {
        std::string fileName;
        std::string fileContent;

        std::cout << "Enter the name of the file: ";
        std::cin >> fileName;
        std::ofstream file("./texts/"+ fileName);
        std::cin.ignore();
        //std::getline(std::cin,fileContent);
        char c;
        loop = true;
        while (std::cin.get(c) && loop)
        {
            if (c == ':')
            {
                while (c != '\n')
                {

                    //shortcuts.find()
                }
                fileContent.pop_back();
                break;
            }
            std::string str;
            fileContent.append(str + c);   
        }
        file.write(fileContent.data(),fileContent.size());
    }
    return 0;
}

int main()
{
    std::system("clear");
    std::vector<std::string> Selectable;
    char Selection;
    int SelectionSize;

    Selectable = {"READ","WRITE","EXIT"};
    SelectionSize = Selectable.size();

    std::cout << "SELECTION: \n" << std::endl;
    for (int i = 0;i < SelectionSize; i++)
    {
        std::cout << "[" << i << "] " << Selectable[i] << std::endl;
    }

    std::cout << '\n' << std::endl;
    std::cin >> Selection;
    Selection -= 48;
    std::system("clear");
    if (Selection >= 0 && Selection < SelectionSize)
    {
        handler(Selectable[Selection]);
    }
    else{
        std::cout << "not exist";
    }
}