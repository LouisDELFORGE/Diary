#include <iostream>
#include <fstream>
#include <vector>
#include <filesystem>
#include <chrono>
#include <iomanip>
#include <map>
#include <functional>
#include <sstream>
#include <termios.h>
#include <unistd.h>

void mainLoop();


void setRawMode(bool enable)
{
    static struct termios oldt, newt;
    if (enable)
    {
        tcgetattr(STDIN_FILENO, &oldt);
        newt = oldt;
        newt.c_lflag &= ~(ICANON | ECHO);
        tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    }
    else
    {
        tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    }
}

void redrawEditor(const std::vector<std::string> &lines, const std::string &header)
{
    std::system("clear");
    std::cout << "WRITE MODE" << std::endl;
    std::cout << header << std::endl;
    std::cout << "Type text. Backspace on an empty line goes to the previous line." << std::endl;
    std::cout << "Type '::exit' on a new line to save and finish." << std::endl;
    std::cout << "--------------------------------------------\n" << std::endl;
    
    for (size_t i = 0; i < lines.size(); ++i)
    {
        std::cout << lines[i] << std::endl;
    }
}

int fileVector(std::vector<std::filesystem::directory_entry> &files)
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
    std::vector<std::filesystem::directory_entry> files;
    
    if (action == "READ")
    {
        std::cout << "Which file do you want to open? :\n" << std::endl;

        fileVector(files);

        char Selection;
        int fileVectorSize = files.size();

        std::cin >> Selection;
        Selection -= 48;
        std::system("clear");
        if (Selection >= 0 && Selection <= fileVectorSize - 1)
        {
            std::filesystem::path filePath = files[Selection];
            std::ifstream file(filePath);
            std::string text;
            std::getline(file, text, '\0');
            std::cout << text << std::endl;
            
            std::cout << "\n";
            std::cin.ignore();
            std::cin.get();
        }
        else
        {
            std::cout << "Doesn't exist \n";
        }
    }
    else if (action == "WRITE")
    {
        std::string fileName;

        std::cout << "Enter the name of the file: ";
        std::cin >> fileName;
        std::cin.ignore();

        std::vector<std::string> lines;
        lines.push_back("");

        auto timeNow = std::chrono::system_clock::to_time_t(std::chrono::system_clock::now());
        std::stringstream ssHeader;
        ssHeader << "Created on: " << std::put_time(std::localtime(&timeNow), "%Y-%m-%d %H:%M:%S") << "\n-------------------\n";

        setRawMode(true);

        while (true)
        {
            redrawEditor(lines, ssHeader.str());

            int c = getchar();
            if (c == EOF) break;

            if (c == 10 || c == 13)
            {

                if (lines.back() == "::exit")
                {
                    lines.pop_back();
                    break;
                }
                lines.push_back("");
            }
            else if (c == 127 || c == 8) 
            {
                if (!lines.back().empty())
                {
                    lines.back().pop_back();
                }
                else if (lines.size() > 1)
                {
                    lines.pop_back();
                }
            }
            else if (c >= 32 && c < 127)
            {
                lines.back().push_back(static_cast<char>(c));
            }
        }

        setRawMode(false);

        std::ofstream file("./texts/" + fileName + ".txt");
        file << ssHeader.str();
        for (const auto &l : lines)
        {
            file << l << "\n";
        }
        std::system("clear");
        std::cout << "File saved successfully!\n";
    }
    else if (action == "DELETE")
    {
        std::cout << "Which file do you want to delete? :\n" << std::endl;

        fileVector(files);

        char Selection;
        int fileVectorSize = files.size();

        std::cin >> Selection;
        Selection -= 48;
        std::system("clear");
        
        if (Selection >= 0 && Selection <= fileVectorSize - 1)
        {
            std::filesystem::path filePath = files[Selection];
            std::filesystem::remove(filePath);
            std::cout << "File successfully deleted!\n";
        }
        else
        {
            std::cout << "Doesn't exist \n";
        }    
    }
    else if (action == "EXIT")
    {
        return 0;
    }
    else if (action == "CLEAR ALL")
    {
        std::vector<std::string> removedFiles;
        for (auto file : std::filesystem::directory_iterator("./texts"))
        {
            removedFiles.push_back(file.path().filename());
            std::filesystem::remove(file);
        }
        if (removedFiles.empty()) return 0;

        std::cout << "Successfully removed: " << std::endl;
        for (size_t i = 0; i < removedFiles.size(); i++)
        {
            std::cout << removedFiles[i] << (i + 1 < removedFiles.size() ? ", " : "\n");
        }
    }
    
    mainLoop();
    return 0;
}

void mainLoop()
{
    std::system("clear");
    std::vector<std::string> Selectable = {"READ", "WRITE", "DELETE", "CLEAR ALL", "EXIT"};
    char Selection;
    int SelectionSize = Selectable.size();

    std::cout << "SELECTION: \n" << std::endl;
    for (int i = 0; i < SelectionSize; i++)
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
    else
    {
        std::cout << "Option does not exist\n";
    }
}

int main()
{
    std::filesystem::create_directory("./texts");
    mainLoop();
    return 0;
}