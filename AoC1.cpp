#include<iostream>
#include<fstream>
#include<vector>
#include<cstdlib>

int main(){
    std::vector<int> numbers;
    std::ifstream inputFile("input.txt");

    while(inputFile.is_open()){
        int num;
        while(inputFile>>num){
            numbers.push_back(num);
        }
        inputFile.close();
    }
    int res=0;
    for(size_t i=0;i<numbers.size();++i){
        for(size_t j=i+1;j<numbers.size();++j){
            for(size_t k=j+1;k<numbers.size();++k){
                int c=numbers[i]+numbers[j]+numbers[k];
                if(c==2020){
                    res=numbers[i]*numbers[j]*numbers[k];
                    break;
                }
            }
            if(res!=0)
                break;
        }
        if(res!=0){
            break;
        }
    }
    std::cout<<res;
    std::cout<<std::endl;
    return 0;
}