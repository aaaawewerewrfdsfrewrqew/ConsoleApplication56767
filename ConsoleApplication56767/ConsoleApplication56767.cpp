#include <iostream>
#include <map>
#include <vector>
#include <string>
#include <fstream>

using namespace std;

class Dictionary {
private:
    map<string, vector<string>> dict;

public:
    void addWord(const string& word, const vector<string>& translations) {
        dict[word] = translations;
    }

    void findWord(const string& word) const {
        auto it = dict.find(word);
        if (it != dict.end()) {
            cout << "Переклади: ";
            for (const auto& t : it->second) {
                cout << t << " ";
            }
            cout << endl;
        }
        else {
            cout << "Слово не знайдено.\n";
        }
    }

    void addTranslation(const string& word, const string& translation) {
        auto it = dict.find(word);
        if (it != dict.end()) {
            it->second.push_back(translation);
        }
        else {
            cout << "Слово не знайдено.\n";
        }
    }

    void removeWord(const string& word) {
        if (dict.erase(word)) {
            cout << "Слово видалено.\n";
        }
        else {
            cout << "Слово не знайдено.\n";
        }
    }

    void showAll() const {
        if (dict.empty()) {
            cout << "Словник порожній.\n";
            return;
        }

        for (const auto& pair : dict) {
            cout << pair.first << " : ";
            for (const auto& t : pair.second) {
                cout << t << " ";
            }
            cout << endl;
        }
    }

    void saveToFile(const string& filename) const {
        ofstream file(filename);
        for (const auto& pair : dict) {
            file << pair.first;
            for (const auto& t : pair.second) {
                file << "," << t;
            }
            file << endl;
        }
        file.close();
        cout << "Збережено у файл.\n";
    }

    void loadFromFile(const string& filename) {
        ifstream file(filename);
        if (!file) {
            cout << "Не вдалося відкрити файл.\n";
            return;
        }

        dict.clear();
        string line;

        while (getline(file, line)) {
            vector<string> data;
            string temp;

            for (char c : line) {
                if (c == ',') {
                    data.push_back(temp);
                    temp.clear();
                }
                else {
                    temp += c;
                }
            }
            data.push_back(temp);

            if (!data.empty()) {
                string word = data[0];
                vector<string> translations(data.begin() + 1, data.end());
                dict[word] = translations;
            }
        }

        file.close();
        cout << "Завантажено з файлу.\n";
    }
};

int main() {
    Dictionary d;
    int choice;

    do {
        cout << "\nМеню:\n";
        cout << "1. Додати слово\n";
        cout << "2. Знайти слово\n";
        cout << "3. Додати переклад\n";
        cout << "4. Видалити слово\n";
        cout << "5. Показати всі слова\n";
        cout << "6. Зберегти у файл\n";
        cout << "7. Завантажити з файлу\n";
        cout << "0. Вихід\n";
        cout << "Ваш вибір: ";
        cin >> choice;

        if (choice == 1) {
            string word;
            int n;
            cout << "Введіть слово: ";
            cin >> word;

            cout << "Кількість перекладів: ";
            cin >> n;

            vector<string> translations(n);
            for (int i = 0; i < n; i++) {
                cout << "Переклад " << i + 1 << ": ";
                cin >> translations[i];
            }

            d.addWord(word, translations);
        }

        else if (choice == 2) {
            string word;
            cout << "Введіть слово: ";
            cin >> word;
            d.findWord(word);
        }

        else if (choice == 3) {
            string word, translation;
            cout << "Введіть слово: ";
            cin >> word;
            cout << "Новий переклад: ";
            cin >> translation;
            d.addTranslation(word, translation);
        }

        else if (choice == 4) {
            string word;
            cout << "Введіть слово: ";
            cin >> word;
            d.removeWord(word);
        }

        else if (choice == 5) {
            d.showAll();
        }

        else if (choice == 6) {
            d.saveToFile("dictionary.txt");
        }

        else if (choice == 7) {
            d.loadFromFile("dictionary.txt");
        }

    } while (choice != 0);

    return 0;
}