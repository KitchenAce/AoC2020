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
        int pos1,pos2;
        char con;
        std::string pass;
        std::string in;
        

        std::getline(iss,in,'-');
        std::istringstream(in)>>pos1;
        std::getline(iss,in,' ');
        std::istringstream(in)>>pos2;
        std::getline(iss,in,':');
        std::istringstream(in)>>con;
        iss>>pass;
        
        bool a = pass.at(pos1-1)==con;
        bool b = pass.at(pos2-1)==con;

        if(a!=b){
            total++;
        }

        
    }
    std::cout<<(total)<<std::endl;
}