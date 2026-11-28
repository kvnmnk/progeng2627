#include <iostream>
#include <fstream>
#include <cstdlib>
#include <string>
#include <vector>

int search_vector(std::string s, const std::vector<std::string>& vin){
    for(int i = 0; i < vin.size(); i++){
        if(vin.at(i) == s){
            return i;
        }
    }
    return -1;
}

void union_vector(const std::vector<std::string>& vin1, const std::vector<std::string>& vin2, std::vector<std::string>& vout){
    for(int j = 0; j < vin1.size(); j++){
        vout.push_back(vin1[j]);
    }

    for(int n1 = 0; n1 < vin2.size(); n1++){
        int s1 = search_vector(vin2[n1], vout);

        if(s1 == -1){
            vout.push_back(vin2[n1]);
        }
    }

}

void intersection_vector(const std::vector<std::string>& vin1, const std::vector<std::string>& vin2, std::vector<std::string>& vout){
    for(int n2 = 0; n2 < vin1.size(); n2++){
        int s2 = search_vector(vin1.at(n2), vin2);

        if(s2 != -1){
            vout.push_back(vin1.at(n2));
        }

        
    }
}

int main(){

    std::ifstream infile;
    infile.open("warehouse1.txt");

    std::vector<std::string> v1, v2, vu, vi;
    std::string tmp;
    while(infile >> tmp){
        v1.push_back(tmp);
    }
    infile.close();

    infile.open("warehouse2.txt");

    while(infile >> tmp){
        v2.push_back(tmp);
    }   
    infile.close();
    
    intersection_vector(v1, v2, vi);
    std::ofstream outfile;
    outfile.open("intersection.txt");

    for(int n4 = 0; n4 < vi.size(); n4++){
        outfile << vi.at(n4) << std::endl;
    }
    outfile.close();

    union_vector(v1, v2, vu);
    outfile.open("union.txt");

    for(int n5 = 0; n5 < vu.size(); n5++){
        outfile << vu.at(n5) << std::endl;
    }

    outfile.close();

}