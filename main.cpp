#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include <bits/stdc++.h>
#include <random>
#include <algorithm>
#include <nlohmann/json.hpp>

struct RockoWord
{
    std::string word;
    std::vector<std::string> relatedWords;
};

std::vector<std::string> splitSentence(std::string sentence);
void saveRockoData(std::vector<RockoWord>& data, const std::string& filename);
bool loadRockoData(std::vector<RockoWord>& data, const std::string& filename);

int main()
{
    //random value initialisation
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> distrib(0, 1000000);
    //for punctuation
    std::bernoulli_distribution questionChance(0.03);
    std::bernoulli_distribution exclamationChance(0.03);
    std::bernoulli_distribution commaChance(0.06);

    //initialise rocko data
    std::vector<RockoWord> rockoData;

    std::string filename = "../data/rockoData.json";
    loadRockoData(rockoData, filename);

    //initialise responses
    std::string userResponse { "" };
    std::string rockoResponse { "Rocko: Hello, I am rocko. Enter / to exit and save new rockoData." };

    std::cout << rockoResponse << std::endl;

    while (userResponse != "/")
    {
        rockoResponse.clear();

        std::cout << "You: ";
        std::getline(std::cin, userResponse);
        if (userResponse == "/") break;

        std::vector<std::string> userInputArray = splitSentence(userResponse);

        //search rocko data for input words
        for (int i = 0; i < userInputArray.size(); i++)
        {
            bool wordFound { false };
            for (int j = 0; j < rockoData.size(); j++)
            {
                if (rockoData[j].word == userInputArray[i])
                {
                    wordFound = true;

                    if (i + 1 < userInputArray.size() && std::find(rockoData[j].relatedWords.begin(), rockoData[j].relatedWords.end(), userInputArray[i + 1]) == rockoData[j].relatedWords.end())
                    {
                        rockoData[j].relatedWords.push_back(userInputArray[i + 1]);
                    }
                }
            }
            if (!wordFound)
            {
                //add word to rocko dataset if not already present
                RockoWord newWord;
                newWord.word = userInputArray[i];
                if (i + 1 < userInputArray.size())
                {
                    newWord.relatedWords.push_back(userInputArray[i+1]);
                }
                rockoData.push_back(newWord);
            }
        }

        std::string lastWord { "" };
        int maxResponseLength = (distrib(gen) % 10) + 7; // Max 12 words in the response
        for (int i = 0; i < maxResponseLength; i++)
        {
            std::string wordToAdd;
            int randItem;

            //if it is the start of a sentence it picks a random word in the input and starts with one of it's relatedWords
            if (i == 0)
            {
                if (userInputArray.size() > 0){
                    randItem = distrib(gen) % userInputArray.size();
                    auto it = std::find_if(rockoData.begin(), rockoData.end(), [&](const RockoWord& word){return word.word == userInputArray[randItem];});
                    RockoWord wordPool = *it;

                    if (wordPool.relatedWords.size() > 0){
                        int randItem2 = distrib(gen) % wordPool.relatedWords.size();
                        wordToAdd = wordPool.relatedWords[randItem2];
                    }
                    else {
                        randItem = distrib(gen) % rockoData.size();
                        wordToAdd = rockoData[randItem].word;
                    }
                }
                else {
                    randItem = distrib(gen) % rockoData.size();
                    wordToAdd = rockoData[randItem].word;
                }
            }
            else //otherwise the answer is influenced by relatedWords
            {
                std::vector<RockoWord> likelyWords;
                for (int j = 0; j < rockoData.size(); j++)
                {
                    int wordCount = count(rockoData[j].relatedWords.begin(), rockoData[j].relatedWords.end(), lastWord);

                    if (wordCount > 0)
                    {
                        likelyWords.push_back(rockoData[j]);
                    }
                }

                if (likelyWords.empty())
                {
                    randItem = distrib(gen) % rockoData.size();
                    wordToAdd = rockoData[randItem].word;
                }
                else
                {
                    randItem = distrib(gen) % likelyWords.size();
                    wordToAdd = likelyWords[randItem].word;
                }

                //maybe add punctuation
                if (questionChance(gen)){
                    wordToAdd.push_back('?');
                }
                else if (questionChance(gen)){
                    wordToAdd.push_back('!');
                }
                else if (commaChance(gen)){
                    wordToAdd.push_back(',');
                }
            }

            //add word to response
            rockoResponse = wordToAdd + " " + rockoResponse;
            lastWord = wordToAdd;
        }

        rockoResponse.pop_back();
        std::cout << "Rocko: " << rockoResponse << "." << std::endl;
    }

    saveRockoData(rockoData, filename);

    return 0;
}

//sentence splitter function
std::vector<std::string> splitSentence(std::string sentence)
{
    std::stringstream ss(sentence);
    std::string word;
    std::vector<std::string> words;
    while (ss >> word)
    {
        words.push_back(word);
    }
    return words;
}

//saving function
void saveRockoData(std::vector<RockoWord>& data, const std::string& filename)
{
    nlohmann::json jsonData;

    for (const auto& word : data)
    {
        nlohmann::json jWord;
        jWord["word"] = word.word;
        jWord["relatedWords"] = word.relatedWords;
        jsonData.push_back(jWord);
    }

    std::ofstream outFile(filename);
    if (outFile.is_open())
    {
        outFile << jsonData.dump(4);
        outFile.close();
        std::cout << "Successfully saved to file: " << filename << std::endl;
    }
    else
    {
        std::cerr << "Error saving to file: " << filename << std::endl;
    }
}

bool loadRockoData(std::vector<RockoWord>& data, const std::string& filename)
{
    std::ifstream inFile(filename);

    if (!inFile.is_open())
    {
        std::cerr << "Error opening file: " << filename << std::endl;
        return false;
    }
    else
    {
        std::cout << "Successfully opened file: " << filename << std::endl;
    }

    nlohmann::json jsonData;
    inFile >> jsonData;
    inFile.close();

    data.clear();

    for (const auto& jWord : jsonData)
    {
        RockoWord word;
        word.word = jWord["word"];
        word.relatedWords = jWord["relatedWords"];
        data.push_back(word);
    }

    return true;
}
