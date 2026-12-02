#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <random>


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
	std::vector<std::string> interfaces = {
    "eth0",
    "eth1",
    "eth2",
    "eth10",
    "eth11",
    "enp0s3",
    "enp0s10",
    "wlan0",
    "wlan1",
    "wlan10",
    "wlp4s0",
    "wlp4s1",
    "wlp4s10",
    "lo",
    "lo0"
	};	
	
	std::vector<std::string> numeric_suffixes = {
    "eth1",
    "eth2",
    "eth10",
    "eth20",
    "eth100",
    "eth001",
    "eth010",
    "eth099",
    "eth1000",
    "eth9999",
    "eth99999",
    "ethabc1",
    "ethabc2",
    "ethabc10",
    "ethabc100"
	};
	
	std::vector<std::string> multisegment = {
    "eth0.1",
    "eth0.2",
    "eth0.10",
    "eth0.20",
    "eth1.1",
    "eth1.10",
    "eth10.1",
    "eth10.10",
    "wlan0.mon1",
    "wlan0.mon2",
    "wlan0.mon10",
    "wlan10.mon1",
    "wlan10.mon23.23",
    "wlan10.mon23.100",
    "wlan10.mon100.1",
    "wlan10.mon100.10"
	};

	std::vector<std::string> corner_cases = {
    "",
    ".",
    "..",
    "...",
    "0",
    "1",
    "10",
    "abc",
    "abc.",
    "abc..",
    ".abc",
    ".abc1",
    ".1",
    ".10",
    "abc.1",
    "abc.10",
    "abc1.",
    "abc10.",
    "abc1.2",
    "abc10.2",
    "abc.abc",
    "abc1.abc",
    "abc.abc1",
    "abc1.abc2"
	};

	std::vector<std::string> evil_cases = {
    "a",
    "a0",
    "a00",
    "a000",
    "a1",
    "a01",
    "a001",
    "a10",
    "a010",
    "a100",
    "a1000",
    "a.0",
    "a.00",
    "a.000",
    "a.1",
    "a.01",
    "a.001",
    "a.10",
    "a.010",
    "a.100",
    "a0.0",
    "a00.0",
    "a000.0",
    "a0.1",
    "a00.1",
    "a000.1",
    "a.0.0",
    "a.0.00",
    "a.00.0",
    "a.1.0",
    "a1.0.0",
    "a1.0.1",
    "a1.1.0"
	};

    std::vector<std::string> my_test {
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

	auto& vec = evil_cases;
	std::random_device rd;
	std::mt19937 gen(rd());
	std::shuffle(vec.begin(), vec.end(), gen);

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

