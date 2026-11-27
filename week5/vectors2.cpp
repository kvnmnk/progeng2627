#include <iostream>
#include <vector>

int search_vector(int n, const std::vector<int>& vin){
    for(int i = 0; i < vin.size(); i++){
        if(vin.at(i) == n){
            return i;
        }
    }
    return -1;
}

int main(){

    std::vector<int> v{1, 5, 8, 3, 6};
    int s = search_vector(5, v);
    std::cout << s << std::endl;

}