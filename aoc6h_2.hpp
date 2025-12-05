#pragma once

#include<bitset>
#include<vector>
#include<fstream>
#include<exception>

namespace aoc6{
    [[nodiscard]] inline std::string arg_parser(int argc,char* argv[]); //No need to reference argc as the copy should be smaller than the reference
    [[nodiscard]] inline std::vector<std::vector<std::bitset<26>>> f_parser(std::ifstream& ifs);
    [[nodiscard]] inline std::ifstream f_open(const std::string& fname);
    [[nodiscard]] inline unsigned int tally(const std::vector<std::vector<std::bitset<26>>>& ca);
}

namespace aoc6{
   std::string arg_parser(int argc,char* argv[]){
            if(argc!=2){
                throw std::runtime_error("Error: bad argument\n Argument: <Filename>");
            }
        return argv[1];
    }
    
    std::vector<std::vector<std::bitset<26>>> f_parser(std::ifstream& ifs){
        std::string line;
        std::vector<std::bitset<26>> ga; //collected answers
        size_t i{0};
        size_t j(0);
        std::vector<std::vector<std::bitset<26>>> ca; //collected of all groups
        std::bitset<26> ia;//individual answers
        while(getline(ifs,line)){
            if(line.empty()){
                i++;
                ca.push_back(ga);
                ga.clear(); //fixes runtime error
                continue;
            }
            for(auto c:line){
                j=c-'a';
                if(j>25)
                    throw std::runtime_error("Input file contains invalid input");
                ia.set(j);
            }
            ga.push_back(ia);
            ia.reset();
        }
        ca.push_back(ga); //lazy hack to fix issue that last set of answer isn't pushed back
        return ca;
    }
    
    std::ifstream f_open(std::string& fname){
        std::ifstream ifs(fname);
        try{
                if(!ifs)
                    throw std::ios_base::failure("Error: couldn't open file "+fname);         
        }
        catch (const std::ios_base::failure&e){
            ifs.clear();
            ifs.close();
            ifs.open("aoc6.txt");
            if(!ifs){
                throw std::runtime_error(e.what());
            }
        }
        return ifs;     
    }
    unsigned int tally(const std::vector<std::vector<std::bitset<26>>>& ca){
        unsigned int sum{};
        std::bitset<26> h;
        h.set();
        for(auto i:ca){
            for(auto j:i){
                h&=j;
            }
            sum+=h.count();
            h.set();
        }
        return sum;
    }
}