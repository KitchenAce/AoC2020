#include<iostream>
#include<exception>
#include<bitset>
#include<vector>
#include<fstream>
#include"aoc6h_2.hpp"


int main(int argc,char*argv[]){
    try{
        std::string fname=aoc6::arg_parser(argc,argv);
        auto ifs=aoc6::f_open(fname);
        auto ca=aoc6::f_parser(ifs);
        auto res=aoc6::tally(ca);
        std::cout<<"Sum of answers in each group is "<<res<<std::endl;
    }
    catch(std::runtime_error&e){
        std::cerr<<e.what()<<std::endl;
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}