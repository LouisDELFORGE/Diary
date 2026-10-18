#include <iostream>
#include <fstream>
#include <vector>
#include <filesystem>

int handler(std::string action)
{
    if (action == "READ")
    {
        std::cout << "What files do you want to open? :\n" << std::endl;
        int i = 0;
        for (const auto file: std::filesystem::directory_iterator{"./texts"})
        {
            std::string fileName;
            fileName = std::filesystem::path(file.path()).filename();
            std::cout << "[" << i++ << "] " << fileName << std::endl;
        }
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