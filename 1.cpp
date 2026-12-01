#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

void parse_name (const std::string& s)
{
    auto dot_it = s.begin();
    while( (dot_it != s.end()) && (*dot_it != '.')  )
    {
        ++dot_it;
    }
    
    //start of num or (exclusive)end of base
    auto it = dot_it;
    while( ( it != s.begin() ) && ( *(it - 1) >= '0' ) && ( *(it - 1) <= '9' )  )
    {
        --it;
    }

    std::string base_name1 = std::string(s.begin(), it);
    std::string num1 = std::string(it, dot_it);
    std::string sub_num1 = std::string(
        ( dot_it != s.end() ) ? (dot_it + 1) : dot_it,
        s.end()
    );
    
    std::cout << "s = " << s << std::endl; 
    std::cout << "base_name = " << base_name1 << std::endl; 
    std::cout << "num = " << num1 << std::endl; 
    std::cout << "sub_num = " << sub_num1 << std::endl; 
}


bool my_cmp(const std::string& s1, const std::string& s2)
{
    return s1 < s2;
}


int main()
{
/*
    std::vector<std::string> vec {
        "eth0",
        "eth3",
        "wlan6",
        "eth5",
        "eth1",
        "eth9",
        "wlan4",
        "eth8",
        "eth2",
        "eth13",
        "wlan10",
        "eth11",
        "eth12",
        "wlan",
        "eth"
    }; 
*/  
    std::vector<std::string> vec {
        "eth0",
        "eth5",
        "eth9",
        "eth228",
        "eth",
        "eth56ETH228",
        "eth56ETH",
        "2",
        "228",
        "",
        "eth0.123",
        "eth5.123",
        "eth9.123",
        "eth228.123",
        "eth.123",
        "eth56ETH228.123",
        "eth56ETH.123",
        "2.123",
        "228.123",
        ".123"
    }; 

    for (const auto& s : vec)
    {
        parse_name(s);
        std::cout << std::endl;
        //std::cout << s << std::endl;
    }
/*
    std::cout << std::endl;
 
    std::sort(vec.begin(), vec.end(), my_cmp);

    for (const auto& s : vec)
    {
        std::cout << s << std::endl;
    }

    return 0;
*/
}

