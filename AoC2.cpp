#include <iostream>
#include <fstream>
#include <string>
#include <sstream>

int main(){
    std::ifstream input{"AoC2_input.txt"};
    std::string line;
    if(!input){
        std::cerr<<"AoC2_input.txt missing"<<std::endl;
        return 1;
    }
    int total{};
    int lc{};
    while(std::getline(input,line)){
        lc++;
        std::istringstream iss(line);
        int min,max;
        char con;
        std::string pass;
        std::string in;
        

        std::getline(iss,in,'-');
        std::istringstream(in)>>min;
        std::getline(iss,in,' ');
        std::istringstream(in)>>max;
        std::getline(iss,in,':');
        std::istringstream(in)>>con;
        iss>>pass;
        
        short int i{};

        for(auto c : pass){
            if(c==con){
                ++i;
            }
            if(i>max){
                total++;
                break;
            }
        }
        if(i<min){
            total++;
        }
    }
    std::cout<<(lc-total)<<std::endl;
}