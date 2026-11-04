#include <iostream>
#include <fstream>
#include <vector>
#include <filesystem>
#include <chrono>
#include <map>
#include <functional>

void mainLoop();

int exitSave(bool &loop)
{
    loop = false;
    return 0;
}

int clear(std::string &content)
{
    content.clear();
    std::system("clear");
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
    std::string fileContent;
    std::unordered_map<std::string,std::function<void()>> shortcuts;

    shortcuts = {
        {"exit",[&loop](){
            exitSave(loop);
        }},
        {"clear",[&fileContent](){
            clear(fileContent);
        }},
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
            std::getline(file,text,'\0');
            std::time_t timeT;
            timeT = std::chrono::system_clock::to_time_t(std::chrono::system_clock::now());
            std::cout << std::put_time(std::localtime(&timeT),"%D %H:%OM \n") << std::endl;
            std::cout << text << std::endl;
            char k = 0;
            std::cout << '\0';
            while (std::cin.get() <= 10){}
        }else
        {
            std::cout << "Doesn't exist \n";
        }
    }
    else if (action == "WRITE")
    {
        std::string fileName;

        std::cout << "Enter the name of the file: ";
        std::cin >> fileName;
        std::ofstream file("./texts/"+ fileName + ".txt");
        std::cin.ignore();
        std::system("clear");
        //std::getline(std::cin,fileContent);
        std::string command;
        char lastC = '\0';
        char c;
        loop = true;
        while (std::cin.get(c) && loop)
        {
            command.clear();
            if (c == ':' && lastC == ':')
            {
                while (std::cin.get(c) && c != '\n' && loop)
                {
                    command.push_back(c);
                }
                if (shortcuts[command])
                {
                    shortcuts[command]();
                    if (command != "clear" && !fileContent.empty())
                        fileContent.pop_back();
                }
            }
            else
            {
                std::string str;
                fileContent.append(str + c);   
                lastC = c;
            }
        }
        file.write(fileContent.data(),fileContent.size());
    }else if (action == "EXIT")
    {
        return 0;
    }else if (action == "CLEAR ALL")
    {
        std::vector<std::string> removedFiles;
        for (auto file : std::filesystem::directory_iterator("./texts"))
        {
            removedFiles.push_back(file.path().filename());
            std::filesystem::remove(file);
        }
        if (removedFiles.size() == 0) return 0;

        std::cout << "Succesfully removed: " << std::endl;
        for (int i = 0; i < removedFiles.size();i++)
        {
            std::cout << removedFiles[0] << ", ";
        }
        std::cout << '\n';
    }
    //std::cout << "STOP";
    mainLoop();
    return 0;
}

void mainLoop()
{
    std::system("clear");
    std::vector<std::string> Selectable;
    char Selection;
    int SelectionSize;

    Selectable = {"READ","WRITE","CLEAR ALL","EXIT"};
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
    //return 0;
}
int main()
{
    mainLoop();
    return 0;
}