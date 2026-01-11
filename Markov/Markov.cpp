#include <iostream>
#include <fstream>
#include <string>
#include <map>  
#include <sstream>
#include <vector>
#include <random>
#include <time.h>
#include <conio.h>
#include <stdio.h>
#include <Windows.h>

using namespace std;



template<size_t N>
int splitString(string(&arr)[N], string str) {
    int count = 0;
    int n = 0;
    istringstream iss(str);
    for (auto it = istream_iterator<string>(iss); it != istream_iterator<string>() && n < N; ++it, ++n){
        arr[n] = *it;
        count++;
    }
    return count;
}

class Markov {
public:
    map <string, vector<string>> hash;
    ifstream input;
    string row;
    string arr[1000];
    int rowSize;
    string firstToken, secondToken;

    Markov(string filename) {
        input.open(filename);

        while (input.peek() != -1) {
            getline(input, row);

            rowSize = splitString(arr, row);

            for (int i = 0; i < rowSize; i++) {
                firstToken = arr[i];
                secondToken = arr[i + 1];
                if (i == 0) {
                    hash["__$"].push_back(firstToken);
                }

                if (hash.find(firstToken) == hash.end()) {

                    vector<string> s;
                    s.push_back(secondToken);
                    pair<string, vector<string>> firstSecond(firstToken, s);
                    hash.insert(firstSecond);
                }
                else {
                    hash[firstToken].push_back(secondToken);
                }

                int punct = secondToken.find(".") + secondToken.find("!") + secondToken.find("?");
                if (punct != -3) {
                    break;
                }
            }

        }
    }

    string randomWord(vector<string> vect);
    void getSentence(string key = "__$");
    void generateMarkovChain();

};

string Markov::randomWord(vector<string> vect) {
    if (vect.size() == 0) {
        std::cout << "Error reading from file source.txt. Please ensure there is only one sentence per line and each sentence ends with punctuation.";
        abort();
        //this is likely because a sentence didnt end with punctuation or it was too long as this can cause problems with splitString.
        //it may also be due to the file not existing
    }
    else {
        int i = rand() % vect.size();
        return vect.at(i);
    }
    return "";
}

void Markov::getSentence(string key) {

    string word = randomWord(hash[key]);
    std::cout << word << " ";
    Sleep(100);
    if (word.find(".") + word.find("!") + word.find("?") == -3) {
        getSentence(word);
    }
    else {
        std::cout << std::endl;
    }
}

void Markov::generateMarkovChain() {
    std::cout << "Press any key to terminate\n\n\n";
    do {
        Sleep(1000);
        getSentence();

    } while (!_kbhit());
}

int main()
{
    srand(time(NULL)); //random seed 

    Markov sourceText("source.txt");
    
    sourceText.generateMarkovChain();

    system("pause");
}
