#include<iostream>
#include<string>
#include<regex>

int main()
{
    //http请求方法+HTTP请求路径+HTTP查询字符串+HTTP协议版本
    //HTTP请求格式：  GET /bitejiuyeke/login?user=xiaoming&password=123123 HTTP/1.1\r\n
    std::string str = "GET /bitejiuyeke/login?user=xiaoming&password=123123 HTTP/1.1\r\n";
    std::smatch matches;
    //请求方法的匹配 GET HEAD POST PUT DELETE....
    std::regex e("(GET|HEAD|POST|PUT|DELETE) ([^?]*)(?:\\?(.*))? (HTTP/1\\.[01])(?:\n|\r\n)?");
    //  GET|HEAD|POST|PUT|DELETE 表示匹配并提取其中任意一个字符串
    //  [^?]匹配非？字符，*表示0次或多次
    //  \\?(.*)  \\?表示原始的？字符，（.*）表示提取？之后的任意字符0次或多次，直到遇到空格
    //  HTTP/1\\.[01]  表示匹配以HTTP/1.开始，后边有个0或1的字符串
    //  (?:\n|\r\n)?    (?: ...)表示匹配某个字符串但是不提取  最后？表示匹配前面的表达式0次或1次


    bool ret = std::regex_match(str,matches,e);
    if(ret == false){
        return -1;
    }
    for(auto &s : matches){
        std::cout << s << std::endl;
    }
    return 0;
}