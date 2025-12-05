#include<iostream>
#include<regex>
#include<string>
#include<sstream>
#include<fstream>
#include<cstddef>
#include<vector>
#include<array>
#include<algorithm>


[[nodiscard]] std::string arg_parser(const int& argc, char* argv[]);
[[nodiscard]] std::vector<std::string> file_parser(std::ifstream& ifs);
[[nodiscard]] std::ifstream file_open(const std::string& fname);
void bp_processor(const std::vector<std::string>& vbp,const size_t lb,const size_t ub, std::vector<int>& sid); //vbp: vector boarding passes, lb: lower bound, ub: upper bound, sid: seat id. vbp and sid size need to be identical.
[[nodiscard]] inline int bp_decoder(const std::string& bp);
[[nodiscard]] int seat_finder(std::vector<int>& sid); //MODIFIES INPUT!!! (Sorts the list)


int main(int argc,char* argv[]){
    std::string fname=arg_parser(argc,argv);
    std::ifstream ifs=file_open(fname);
    std::vector<std::string> vbp=file_parser(ifs);
    std::vector<int>sid(vbp.size(),0);
    bp_processor(vbp,0,static_cast<size_t>(vbp.size()-1),sid);
    int seat=seat_finder(sid);
    if (seat==-1){
        std::cerr<<"Error: no missing seat found\n";
        std::exit(0);
    }
    std::cout<<"Missing Seat: "<<seat<<std::endl;
    return EXIT_SUCCESS;
}

std::string arg_parser(const int& argc, char* argv[]){
    if(argc!=2){
        std::cerr<<"Error: argument count incorrect\nInput format: <filename>\n";
        std::exit(EXIT_FAILURE);
    }
    return argv[1];
}
std::ifstream file_open(const std::string& fname){
    std::ifstream ifs(fname);
    if(!ifs.is_open()){
        std::cerr<<"Error: couldn't open file\n";
        std::exit(EXIT_FAILURE);
    }
    return ifs;
}
std::vector<std::string> file_parser(std::ifstream& ifs){
    static const std::regex pattern(R"(^[FB]{7}[LR]{3}$)");
    std::string line;
    long long unsigned int lc{};
    while(getline(ifs,line)){
        if(!std::regex_match(line,pattern)){
            std::cerr<<"Error: file contains invalid patterns\n";
            std::exit(1);
        }
        ++lc;
    }
    ifs.clear();
    ifs.seekg(0);
    std::vector<std::string> bp; //boarding passes
    bp.reserve(lc);
    while(getline(ifs,line)){
        bp.push_back(line);
    }
    return bp;
}
void bp_processor(const std::vector<std::string>& vbp,const size_t lb,const size_t ub, std::vector<int>& sid){
    if(vbp.size()!=sid.size()){
        std::cerr<<"Error: vbp and sid are not the same size\n";
        std::exit(EXIT_FAILURE);
    }
    for(size_t i=lb;i<=ub;++i){
        sid[i]=bp_decoder(vbp.at(i));
    }
    return;
}
int bp_decoder(const std::string& bp){
    int lr{0},ur{127},lc{0},uc{7};//lr: lower row, ur: upper row, lc: lower column, uc: upper column
    for(size_t i=0; i<6 ; ++i){ //I had considered breaking bp into two substrings to use range-for, but I felt it introduced two uneeded variables. Plus the last input is handled differently.
        if(bp.at(i)=='F'){
            ur=(ur+lr)/2; //return floor of the devision. Need to verify if my intuition about this is correct.
        }
        else if(bp.at(i)=='B'){
            lr=(ur+lr+1)/2; //returns ceiling of the division. Need to verify if my intuition is correct about this.
        }
        else{
            std::cerr<<"Error: P1 decoder incountered val:"<<bp.at(i)<<"\nValues should only be F or B\n";
            std::exit(EXIT_FAILURE);
        }
    }
    
    int r;
    
    if(bp.at(6)=='F'){
        r=lr; //return floor of the devision. Need to verify if my intuition about this is correct.
    }
    else if(bp.at(6)=='B'){
        r=ur; //returns ceiling of the division. Need to verify if my intuition is correct about this.
    }
    else{
        std::cerr<<"Error: P1 decoder incountered val:"<<bp.at(6)<<"\nValues should only be F or B\n";
        std::exit(EXIT_FAILURE);
    }

    for(size_t i=7; i<9 ; ++i){ //I had considered breaking bp into two substrings to use range-for, but I felt it introduced two uneeded variables. Plus the last input is handled differently.
        if(bp.at(i)=='L'){
            uc=(uc+lc)/2; //return floor of the devision. Need to verify if my intuition about this is correct.
        }
        else if(bp.at(i)=='R'){
            lc=(uc+lc+1)/2; //returns ceiling of the division. Need to verify if my intuition is correct about this.
        }
        else{
            std::cerr<<"Error: P2 decoder incountered val:"<<bp.at(i)<<"\nValues should only be R or L\n";
            std::exit(EXIT_FAILURE);
        }
    }

    int c{};

    if(bp.at(9)=='L'){
        c=lc; //return floor of the devision. Need to verify if my intuition about this is correct.
        }
    else if(bp.at(9)=='R'){
        c=uc;; //returns ceiling of the division. Need to verify if my intuition is correct about this.
    }
    else{
         std::cerr<<"Error: P2 decoder incountered val:"<<bp.at(9)<<"\nValues should only be R or L\n";
         std::exit(EXIT_FAILURE);
    }

    return r*8+c;
}
int seat_finder(std::vector<int>& sid){
    std::ranges::sort(sid);
    for(size_t i=1; i<sid.size();++i){
        if(sid[i]-1!=sid[i-1]){
            return sid[i-1]+1; //returns missing seat value
        }
    }
    return -1; //declares there's no missing seat
}