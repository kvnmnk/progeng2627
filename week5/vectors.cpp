#include <iostream>
#include <vector>

int main(){

    int n, s, tmp, total = 0;
    std::vector<int> v, pos;
    std::cout << "please enter n:" << std::endl;
    std::cin >> n;

    for(int i = 0; i < n; i++){
        std::cout << "please enter a number:" << std::endl;
        std::cin >> tmp;
        v.push_back(tmp);
    }

    std::cout << "please enter s:" << std::endl;
    std::cin >> s;

    for(int j = 0; j < n; j++){
        if(v.at(j) == s){
            total++;
            pos.push_back(j);
        }

    }

    std::cout << "there are " << total << " occurences of " << s << std::endl;
    for(int t = 0; t < pos.size(); t++){
        std::cout << pos.at(t) << std::endl;
    }
}