#include<string>
#include<sstream>
#include<fstream>
#include<cstddef>
#include<utility>
#include<vector>
#include<array>
#include<iostream>
#include<algorithm>
#include<regex>
#include<unordered_set>

enum FieldIndex : std::size_t {
    BYR,
    IYR,
    EYR,
    HGT,
    HCL,
    ECL,
    PID,
    CID,
    FIELD_COUNT
};
std::string parse_arg(const int argc,char* argv[]);
std::ifstream open_file(const std::string& fname);
std::vector<std::pair<std::string,std::string>> parse_file(std::ifstream& in);
bool check_passport(const std::vector<std::pair<std::string,std::string>>& passport);
bool check_field(const std::pair<std::string,std::string>& field,size_t fi);

int main(int argc,char* argv[]){
    std::string fname=parse_arg(argc,argv);
    std::ifstream ifs=open_file(fname);
    
    unsigned int v_count{};
    std::vector<std::pair<std::string,std::string>> passport{};
    while(ifs.peek()!=EOF){
        passport=parse_file(ifs);
        v_count+=static_cast<unsigned int>(check_passport(passport));
    }
    std::cout<<v_count<<std::endl;
    return EXIT_SUCCESS;
}

std::string parse_arg(const int argc,char* argv[]){
    if(argc!=2){
        std::cerr<<"Bad Input: <input file>\n";
        std::exit(EXIT_FAILURE);
    }
    return std::string(argv[1]);
};

std::ifstream open_file(const std::string& fname){
    std::ifstream ifs(fname);

    if(!ifs){
        std::cerr<<"Error: couldn't open file\n";
        std::exit(EXIT_FAILURE);
    }

    return ifs;
}

//for conveniance, only reports one passport at a time
std::vector<std::pair<std::string,std::string>> parse_file(std::ifstream& in){
    std::vector<std::pair<std::string,std::string>> passport;
    std::string line;
    size_t colon{};
    std::pair<std::string,std::string> field;
    std::istringstream iss;
    while(getline(in,line)){
        if(line.empty()){
            break;
        }
        //lazy hack to fix bug
        iss.str(line); 
        while(getline(iss,line,' ')){
            colon=line.find(':');
            field.first=line.substr(0,colon);
            field.second=line.substr(colon+1);
            passport.push_back(field);
        }
        iss.clear();
    }
    return passport;
}

bool check_passport(const std::vector<std::pair<std::string,std::string>>& passport){
    std::array<bool,FIELD_COUNT> flag{};
    flag[CID]=true;
    static std::array<std::pair<std::string,size_t>,FIELD_COUNT> con {{
    {"byr", BYR},
    {"iyr", IYR},
    {"eyr", EYR},
    {"hgt", HGT},
    {"hcl", HCL},
    {"ecl", ECL},
    {"pid", PID},
    {"cid", CID}
}};
    for(const auto& field:passport){
        for(const auto& c:con){
            if(field.first==c.first){
                flag.at(c.second)=check_field(field,c.second);
                break;
            }
        }
    }
    bool ret=true;
    for(const auto f:flag){
        if(!f){
            ret=false;
            break;
        }
    }
    return ret;
}

bool check_field(const std::pair<std::string,std::string>& field,size_t fi){
    switch(fi){
        case BYR:{
            int val=std::stoi(field.second); //technically uneeded, but keeps code clean
            return (val>=1920&&val<=2002);}
        case IYR:{
            int val=std::stoi(field.second);
            return (val>=2010&&val<=2020);}
        case EYR:{
            int val=std::stoi(field.second);
            return (val>=2020&&val<=2030);}
        case HGT:{
            size_t pos=field.second.find_first_of("ci");
            if(pos==std::string::npos)
                return false;
            std::string unit = field.second.substr(pos);
            int val=std::stoi(field.second.substr(0,pos));
            if(unit=="cm"){
                return(val>=150&&val<=193);
            }
            else if(unit=="in"){
                return(val>=59&&val<=76);
            }
            else{
                return false;
            }}
        case HCL:{
            static std::regex pattern(R"(^#[0-9a-f]{6}$)");
            if (std::regex_match(field.second,pattern)){
                return true;
            }
            else
                return false;}
        case ECL:{
            static std::unordered_set<std::string> ec{"amb","blu","brn","gry","grn","hzl","oth"};
            return ec.contains(field.second);}
        case PID:{
            static std::regex pattern(R"(^\d{9}$)");
            return std::regex_match(field.second,pattern);}
        case CID:
            return true;
        default :
            std::cerr<<"How did you get here?";
            std::exit(EXIT_FAILURE);
    }
}