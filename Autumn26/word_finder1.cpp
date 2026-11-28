#include <iostream>
#include <vector>
#include <iomanip>
#include <fstream>
#include <sstream>
#include <string>

bool word_compare(const std::string& currentword, const std::vector<std::string>& words){
    for(int i = 0; i < words.size();i++){
        if(currentword == words[i]){
            return true;
        }
    }
    return false;
}
void row_search(
    const std::vector<std::string>& grid, 
    const std::vector<std::string>& words,
    std::vector<std::string>& solution,
    std::vector<std::string>& found,
    int row
){
   for(int i =0;i < grid[row].size();i++){
      std::string currentword = "";
      for(int j = i; j < grid[row].size();j++){
        currentword = currentword + grid[row][j];

        if(word_compare(currentword,words)){
            for(int k =0; k < currentword.size();k++){
                solution[row][i+k] = grid[row][i+k];
                found.push_back(currentword);
            }
        }
      }
   }
}
void column_search(
    const std::vector<std::string>& grid, 
    const std::vector<std::string>& words,
    std::vector<std::string>& solution,
    std::vector<std::string>& found,
    int column
){
    for(int i=0;i<grid.size();i++){
        std::string currentword = "";
        for(int j = i;j<grid.size();j++){
            currentword = currentword + grid[j][column];
            
            if(word_compare(currentword, words)){
                for(int k = 0;k<currentword.size();k++){
                    solution[i+k][column] = grid[i+k][column];
                    found.push_back(currentword);
                }
            }
        }
    }
}

void solution_set(std::vector<std::string>& solution, const std::vector<std::string>& grid){
    for(int i = 0; i < grid.size();i++){
        std::string x = "";
        for(int j = 0; j < grid[i].size();j++){
            x.push_back('#');
        }
        solution.push_back(x);
    }
}

void find_words(
    const std::vector<std::string>& grid, 
    const std::vector<std::string>& words,
    std::vector<std::string>& solution,
    std::vector<std::string>& not_found
){
    solution_set(solution,grid);
    std::vector<std::string> found;
    for(int i = 0; i < grid.size();i++){
        row_search(grid,words,solution, found, i);
        column_search(grid,words,solution, found, i);
    }
    for(int i =0;i < words.size();i++){
        bool check = false;
        for(int j = 0; j < found.size();j++){
            if(found[j] == words[i]){
                check = true;
            }
        }
        if(!check){
            not_found.push_back(words[i]);
        }
    }

}

int main(){

    std::vector<std::string> grid = {
        "xappleg",
        "dzeazkg",
        "zwazzbx",
        "dxnqzoy",
        "qyueytp",
        "pythtyg"
    };

    std::vector<std::string> words = {"peanut", "bot", "mango", "apple", "cinnamon"};
    std::vector<std::string> solution;
    std::vector<std::string> not_found;

    find_words(grid, words, solution, not_found); 

    std::vector<std::string> expected_solution = {
        "#apple#",
        "##e####",
        "##a##b#",
        "##n##o#",
        "##u##t#",
        "##t####"
    };

    std::vector<std::string> expected_not_found = {"mango", "cinnamon"};

    if( (solution == expected_solution) && (not_found == expected_not_found) ){
        std::cout << "test passed" << std::endl;
    }
    else{
        std::cout << "test failed" << std::endl;
    }

    std::cout << "solution:" << std::endl;
    for(int i = 0; i < solution.size(); i++){
        std::cout << solution[i] << std::endl;
    }

    std::cout << "not found:" << std::endl;
    for(int i = 0; i < not_found.size(); i++){
        std::cout << not_found[i] << std::endl;
    }

}