#include <iostream>
#include <fstream>
#include <string>

using namespace std;

struct sSchoolkid {
    string surname;
    string name;
    int height;
    int weight;
};

int main() {
    int KidCount;
    int HeightLimit;
    sSchoolkid kidList[99];

    cout << "Kids Count " << endl;
    cin >> KidCount;

    cout << "Height Limit " << endl;
    cin >> HeightLimit;

    ifstream fin("file.txt");

    if (fin.is_open() == 0) {
        cout << "Error of Open" << endl;
    }
    else {
        // читаю всех школьников из файла
        for (int KidIndex = 0; KidIndex < KidCount; ++KidIndex) {
            fin >> kidList[KidIndex].surname
                >> kidList[KidIndex].name
                >> kidList[KidIndex].height
                >> kidList[KidIndex].weight;
        }

        int FoundCount = 0;
        int SumHeight = 0;
        int SumWeight = 0;
        int MaxIndex = -1;

        // вывожу тех, кто выше заданного роста
        cout << "Kids with height over " << HeightLimit << ":" << endl;
        for (int KidIndex = 0; KidIndex < KidCount; ++KidIndex) {
            if (kidList[KidIndex].height > HeightLimit) {
                cout << kidList[KidIndex].surname << " "
                    << kidList[KidIndex].name << " "
                    << kidList[KidIndex].height << " "
                    << kidList[KidIndex].weight << endl;

                SumHeight = SumHeight + kidList[KidIndex].height;
                SumWeight = SumWeight + kidList[KidIndex].weight;
                FoundCount++;

                // запоминаю самого высокого из найденных
                if (MaxIndex == -1 ||
                    kidList[KidIndex].height > kidList[MaxIndex].height) {
                    MaxIndex = KidIndex;
                }
            }
        }

        if (FoundCount > 0) {
            cout << "Average Height "
                << SumHeight * 1.0 / FoundCount << endl;
            cout << "Average Weight "
                << SumWeight * 1.0 / FoundCount << endl;
            cout << "Tallest: " << kidList[MaxIndex].surname << " "
                << kidList[MaxIndex].name << " "
                << kidList[MaxIndex].height << endl;
        }
        else {
            cout << "No kids found" << endl;
        }

        fin.close();
    }

    //system("pause");

    return 0;
}

