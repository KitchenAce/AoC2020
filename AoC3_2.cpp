#include<fstream>
#include<sstream>
#include<string>
#include<iostream>
#include<vector>
#include<tuple>
#include<cstdlib>
#include<array>

std::tuple<int,int> parse_file(std::ifstream& in,std::vector<bool>& area);
std::string parse_arg(int argc,char* argv[]);
int nav_area(std::vector<bool>& area,int height, int width,int right,int down);
long int sum_res(std::vector<bool>& area,int height, int width);

int main(int argc, char* argv[]){
    auto fname=parse_arg(argc,argv);
    std::ifstream ifs(fname);
    if(!ifs){
        std::cerr<<"Error: invalid filename\n";
        std::exit(1);
    }
    std::vector<bool> area;
    auto[width,height]=parse_file(ifs,area);
    long int result = sum_res(area,height,width);
    std::cout<<result<<std::endl;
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
std::string parse_arg(int argc,char* argv[]){
    if(argc!=2){
        std::cerr<<"Bad input: <char input file>\n";
        std::exit(1);
    }
    std::string fname=argv[1];

    return fname;
}
int nav_area(std::vector<bool>& area,int height, int width,int right,int down){
    std::array<size_t,2> pos{}; //<horizontal pos, vertical pos>
    int tree_count{};
 while (pos.at(1) < height) {
    tree_count += area.at(pos.at(0) + pos.at(1) * width);
    pos.at(0) += right;
    if (pos.at(0) >= width)
        pos.at(0) -= width;
    pos.at(1) += down;
}
    return tree_count;
}
long int sum_res(std::vector<bool>& area,int height, int width){
    std::istringstream iss{};
    std::string line;
    long int result{1};
    int right{},down{};
    while(true){
        iss.clear();
        std::cout<<"Input slope<right,down>, input <0,0> to end :";
        std::getline(std::cin,line);
        iss.str(line);
        if(!(iss>>right>>down)){
            std::cout<<"\nInvalid input\n";
            continue;
        }
        if(right==0&&down==0){
            break;
        }
        result*=nav_area(area,height,width,right,down);
    }
    return result;
}