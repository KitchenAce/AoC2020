#include<fstream>
#include<sstream>
#include<string>
#include<iostream>
#include<vector>
#include<tuple>
#include<cstdlib>
#include<array>

std::tuple<int,int> parse_file(std::ifstream& in,std::vector<bool>& area);
std::tuple<int,int,std::string> parse_arg(int argc,char* argv[]);
int nav_area(std::vector<bool>& area,int height, int width,int right,int down);

int main(int argc, char* argv[]){
    auto[right,down,fname]=parse_arg(argc,argv);
    std::ifstream ifs(fname);
    if(!ifs){
        std::cerr<<"Error: invalid filename\n";
        std::exit(1);
    }
    std::vector<bool> area;
    auto[width,height]=parse_file(ifs,area);
    std::cout<<nav_area(area,height,width,right,down)<<std::endl;
    return 0;
}

std::tuple<int,int> parse_file(std::ifstream& in,std::vector<bool>& area){
    std::string line;
    int width{};
    int height{};
    while(getline(in,line)){
        height++;
        for(auto c:line){
            area.push_back((c=='#')); //remember true means tree
        }
    }
    width=line.size();
    return std::make_tuple(width,height);
}
std::tuple<int,int,std::string> parse_arg(int argc,char* argv[]){
    if(argc!=4){
        std::cerr<<"Bad input: <int right> <int down> <char input file>\n";
        std::exit(1);
    }
    int right=std::stoi(argv[1]);
    int down=std::stoi(argv[2]);
    std::string fname=argv[3];

    return std::make_tuple(right,down,fname);
}
int nav_area(std::vector<bool>& area,int height, int width,int right,int down){
    std::array<size_t,2> pos{}; //<horizontal pos, vertical pos>
    int tree_count{};
    while(pos.at(1)<height){
        tree_count+=area.at(pos.at(0)+pos.at(1)*width);
        pos.at(0)+=right;
        if(pos.at(0)>=width){
            pos.at(0)-=width;
        }
        pos.at(1)+=down;
    }
    return tree_count;
}
