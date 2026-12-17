#include<iostream>
#include<map>
#include<string>
#include<vector>
#include<set>
#include"ReadFile.h"
#include"Utils.h"

using std::cout;
using std::endl;
using std::map;
using std::string;
using std::vector;
using std::set;

vector<string> data;

void readInput(const string &fileName)
{
	data.clear();
	ReadFile inf(fileName);
	string ss;
	while(inf.readLine(ss))
	{
		if(ss.empty()) continue;
		data.push_back(ss);
	}
	inf.close();
}

bool eval(int lh, int rh, const string &op)
{
	if(op == ">") return (lh > rh);
	if(op == "<") return (lh < rh);
	if(op == ">=") return (lh >= rh);
	if(op == "<=") return (lh <= rh);
	if(op == "==") return (lh == rh);
	if(op == "!=") return (lh != rh);
	return false;
}

void calc()
{
	set<string> all;
	map<string,int> mp;
	for(const string &ss : data)
	{
		vector<string> tkns;
		Utils::tokenize(ss, " ", tkns);
		mp[tkns[0]] = 0;
		mp[tkns[4]] = 0;
		all.insert(tkns[0]);
		all.insert(tkns[4]);
	}

	int mxAll = INT_MIN;
	for(const string &ss : data)
	{
		vector<string> tkns;
		Utils::tokenize(ss, " ", tkns);
		int lh = mp[tkns[4]];
		int rh = std::stoi(tkns[6]);
		if(eval(lh, rh, tkns[5]))
		{
			if(tkns[1] == "inc")
				mp[tkns[0]] = mp[tkns[0]] + std::stoi(tkns[2]);
			else
				mp[tkns[0]] = mp[tkns[0]] - std::stoi(tkns[2]);
			int val = mp[tkns[0]];
			if(val > mxAll) mxAll = val;
		}
	}

	int mx = INT_MIN;
	for(const string &key : all)
	{
		int val = mp[key];
		if(val > mx) mx = val;
	}

	cout << "PART1 answer = " << mx << endl;
	cout << "PART2 answer = " << mxAll << endl;
}

int main()
{
	readInput("test_input.txt");
	calc();
	readInput("input.txt");
	calc();
	return 0;
}
