#include <iostream>
#include <string>
#include <cmath>
#include <cstdlib>
#include <fstream>
#include <vector>

void sol_array(const int rows, const int columns, std::vector<std::string>& solution){
    std::string line;
    for (int amnt = 0; amnt < columns; amnt++){
        line += "#";
    }
    for (int amnt = 0; amnt < rows; amnt++){
        solution.push_back(line);
    }
}

bool horiz_search(
     const int rows,
     const int columns,
     const std::string word,
     const std::vector<std::string>& grid,
     std::vector<std::string>& solution){
    bool found2 = false, return_var = false;
    for(int r = 0; r < rows && !found2; r++){
        for(int c = 0; c < columns && !found2; c++){
            if (grid[r][c] == word [0]){
                if(c + word.size() <= columns)
                {
                    bool match = true;
                    int i = 0;

                    while(i < word.size() && match)
                    {
                        if(grid[r][c + i] != word[i])
                        {
                            match = false;
                        }
                        i++;
                    }

                    if(match)
                    {
                        for(int j = 0; j < word.size(); j++)
                        {
                            solution[r][c + j] = word[j];
                        }
                        return_var = true;
                        found2 = true;
                    }
                }
            }
        }
    }
    return return_var;
}

bool vert_search(
     const int rows,
     const int columns,
     const std::string word,
     const std::vector<std::string>& grid,
     std::vector<std::string>& solution){
    bool found2 = false, return_var = false;
    for(int r = 0; r < rows && !found2; r++){
        for(int c = 0; c < columns && !found2; c++){
            if (grid[r][c] == word [0]){
                if(r + word.size() <= rows)
                {
                    bool match = true;
                    int i = 0;

                    while(i < word.size() && match)
                    {
                        if(grid[r + i][c] != word[i])
                        {
                            match = false;
                        }
                        i++;
                    }

                    if(match)
                    {
                        for(int j = 0; j < word.size(); j++)
                        {
                            solution[r + j][c] = word[j];
                        }
                        return_var = true;
                        found2 = true;
                    }
                }
            }
        }
    }
    return return_var;
}

void find_words(
    const std::vector<std::string>& grid, 
    const std::vector<std::string>& words,
    std::vector<std::string>& solution,
    std::vector<std::string>& not_found){
    int rows = grid.size(), cols = grid[0].size();
    bool found;
    std::string word;
    std::vector<std::string> empty_sol;
    sol_array(rows,cols,empty_sol);
    for(int ind = 0 ; ind < words.size() ; ind++){
        found = false;
        word = words[ind];
        found = horiz_search(rows, cols, word, grid, empty_sol);
        if (!found){
            found = vert_search(rows, cols, word, grid, empty_sol);
        }
        if (!found){
            not_found.push_back(word);
        }

    }
    solution = empty_sol;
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