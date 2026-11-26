#include <iostream>
#include <string>
#include <cmath>
#include <cstdlib>
#include <fstream>
#include <vector>

int twod_to_oned(int row, int col, int rowlen){
    return row*rowlen+col;
}
void get_subsq(int subs, const std::vector<int>& in, std::vector<int>& out){
    int size = std::sqrt(in.size());
    int subsq_size = std::sqrt(size);
    int counter = 0, row, column;
    for (int r1 = 0; r1 < size ; r1 += subsq_size){
        for (int c1 = 0; c1 <size ; c1 += subsq_size){
            if (counter == subs){
                row = r1;
                column = c1;
            }
            counter += 1;
        }
    }
    for (int r2 = row; r2 < row + subsq_size; r2++){
        for (int c2 = column; c2 < column + subsq_size; c2++){
            out.push_back(in[twod_to_oned(r2,c2,size)]);
        }
    }
}

int main(){
    std::vector<int> v1 = {1, 2, 3, 4, 4, 1, 2, 76, 4, 4, 4, 1, 9, 4, 1, -7}, v2;
    get_subsq(3,v1,v2);
    for (int i=0 ; i < v2.size(); i++){
        std::cout << v2[i] << std::endl;
    }
}