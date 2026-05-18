#include<iostream>
#include<string>
#include<functional>
#include<vector>

void print(const std::string &str,int num){
    std::cout << str << num << std::endl;
}

int main(){
    using Task = std::function<void()>;
    std::vector<Task> arr;
    arr.push_back(std::bind(print,"hello",10));
    arr.push_back(std::bind(print,"leihao",10));
    arr.push_back(std::bind(print,"nihao",10));
    arr.push_back(std::bind(print,"ilove yu",10));

    for(auto &f : arr){
        f();
    }
    return 0;
}