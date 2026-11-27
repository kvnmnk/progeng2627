#include <iostream>

int smallest_factor(int n){

    for(int i = 2; i < n; i++){
        if((n % i) == 0){
            return i;
        }
    }
        
    return 0;
}


int main(){
    int n1, n2;
    std::cin >> n1 >> n2;

    for(int i = n1; i < n2 + 1; i++){
        int val = smallest_factor(i);
        if(val == 0){
            std::cout << i << std::endl;
        }
    }
}
