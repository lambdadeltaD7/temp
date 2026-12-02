#include <iostream>
#include <vector>
#include <string>
#include <algorithm>


std::pair
<
	std::string::const_iterator,
	std::string::const_iterator
>
split(const std::string& s)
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
	
	return std::pair{it, dot_it};
}

bool my_cmp (const std::string& s1, const std::string& s2)
{
	auto [it1, dot_it1] = split(s1);
    std::string base_name1 = std::string(s1.begin(), it1);

	auto [it2, dot_it2] = split(s2);
    std::string base_name2 = std::string(s2.begin(), it2);

	if ( base_name1 != base_name2 )
	{
		return base_name1 < base_name2;
	}
	

    std::string num1 = std::string(it1, dot_it1);
    std::string num2 = std::string(it2, dot_it2);

	if ( num1 != num2 )
	{
		return
			( ( num1 != "" ) ? std::stoi(num1) : -1 ) <
			( ( num2 != "" ) ? std::stoi(num2) : -1 );
	}


    std::string sub_num1 = std::string(
        ( dot_it1 != s1.end() ) ? (dot_it1 + 1) : dot_it1,
        s1.end()
    );
    std::string sub_num2 = std::string(
        ( dot_it2 != s2.end() ) ? (dot_it2 + 1) : dot_it2,
        s2.end()
    );

	return
		( ( sub_num1 != "" ) ? std::stoi(sub_num1) : -1 ) <
		( ( sub_num2 != "" ) ? std::stoi(sub_num2) : -1 );
	
}


bool my_cmp2 (const std::string& s1, const std::string& s2)
{
	auto [it1, dot_it1] = split(s1);
    std::string base_name1 = std::string(s1.begin(), it1);

	auto [it2, dot_it2] = split(s2);
    std::string base_name2 = std::string(s2.begin(), it2);

	if ( base_name1 != base_name2 )
	{
		return base_name1 < base_name2;
	}
	

    std::string num1 = std::string(it1, dot_it1);
    std::string num2 = std::string(it2, dot_it2);

	if ( num1 != num2 )
	{
		return
			( ( num1 != "" ) ? std::stoi(num1) : -1 ) <
			( ( num2 != "" ) ? std::stoi(num2) : -1 );
	}


    std::string postfix1 = std::string(
        ( dot_it1 != s1.end() ) ? (dot_it1 + 1) : dot_it1,
        s1.end()
    );
    std::string postfix2 = std::string(
        ( dot_it2 != s2.end() ) ? (dot_it2 + 1) : dot_it2,
        s2.end()
    );

	return (postfix1 != postfix2) ? my_cmp2(postfix1, postfix2) : false;
}

int main()
{
    std::vector<std::string> vec {
        "et1h0",
        "eth32",
        "wlan6.10",
        "eth6.20",
        "eth1",
        "eth9",
        "wlan4",
        "eth08",
        "eth2",
        "eth13",
        "wlan6.11",
		"wlan6.9",
        "eth11.12",
        "eth12.13",
        "wlan",
        "eth0",
        "eth3",
        "wlan6",
        "eth5",
        "eth1",
        "eth9",
        "wlan4",
        "eth11.11",
        "eth12.12",
        "eth08",
        "eth2",
        "eth13",
        "wlan10",
        "eth11",
        "eth12",
        "wlan",
        "eth",
        "eth0",
        "eth5",
        "eth9",
        "eth11.10",
        "eth12.11",
        "eth228",
        "eth",
        "eth56ETH228",
        "eth56ETH",
        "2",
        "228",
        "",
        "eth0.123",
        "eth05.123",
        "eth9.123",
        "eth228.123",
        "eth.123",
        "eth56ETH228.123",
        "eth56ETH.123",
        "2.123",
        "228.123",
        ".123",
		"."
    }; 

	my_cmp2("","");
    for (const auto& s : vec)
    {
        std::cout << s << std::endl;
    }

    std::cout << "###############################" << std::endl;
 
    std::sort(vec.begin(), vec.end(), my_cmp2);

    for (const auto& s : vec)
    {
        std::cout << s << std::endl;
    }

    return 0;

}

