// serialization.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//

#include <iostream>
#include <fstream>
#include <string>

//using namespace std;

struct ListNode
{
    ListNode* prev = nullptr;
    ListNode* next = nullptr;
    ListNode* rand = nullptr;

    std::string data;
};

class Serialization
{
private:
    ListNode* head = nullptr;
    std::string line;
    int count = 0;
public:
    void ReadFile(std::string fileName) //Функция чтения файла и заполнения списка
    {
        std::ifstream file(fileName);
        if (!file.is_open()) 
        {
            std::cout << "File opening error: " << fileName << std::endl;
            return;
        }

        while (std::getline(file, line)) { count++; }
        file.clear();
        file.seekg(0, std::ios::beg);

        head = new ListNode[count];
        int index = 0;

        while (std::getline(file, line))
        {
            int separPos = line.find(";");
            if (separPos != std::string::npos)
            {
                std::string fileData = line.substr(0, separPos);
                int randIndex = std::stoi(line.substr(separPos+1));

                if (index != count)
                {
                    head[index].data = fileData;

                    if (index > 0)
                    {
                        head[index].prev = &head[index - 1];
                        head[index - 1].next = &head[index];
                    }
                    if (randIndex != -1)
                    {
                        head[index].rand = &head[randIndex];
                    }
                    
                    index++;
                }
            }
        }
        
        file.close();
    };

    void WriteFile(std::string fileName) //Функция записи в файл из списка
    {
        if (!head)
        {
            std::cout << "List is not filled!" << std::endl;
        }
        std::ofstream file(fileName, std::ios::binary);
        if (!file.is_open()) 
        {
            std::cout << "File opening error: " << fileName << std::endl;
            return;
        };
        ListNode* writeLN = &head[0];
        while (writeLN)
        {
            file.write(reinterpret_cast<char*>(writeLN),sizeof(ListNode));
            writeLN = writeLN->next;
        }
        file.close();

        delete writeLN;
        delete head;
    };
};

int main()
{
    Serialization work;
    work.ReadFile("inlet.in");
    work.WriteFile("outlet.out");
    return 0;
}