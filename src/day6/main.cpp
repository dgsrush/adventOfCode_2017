#include<iostream>
#include<string>
#include<vector>
#include<set>
#include"ReadFile.h"
#include"StrUtils.h"

using std::cout;
using std::endl;
using std::string;
using std::vector;
using std::set;

vector<int> data;
set<string> history;
int cnt = 0;
int start = 0;
int val = 0;

void readInput()
{
	ReadFile inf("input.txt");
	//ReadFile inf("test_input.txt");
	string ss;
	inf.readLine(ss);
	inf.close();
	StrUtils::tokenizeInt(ss, "	", data);
}

string makeKey()
{
	string key = "";
	for(int i : data)
		key += std::to_string(i) + ":";
	return key;
}

int getStartIndex()
{
	int index = 0;
	int mx = data[0];
	for(int i = 1; i < data.size(); i++)
	{
		if(data[i] > mx)
		{
			mx = data[i];
			index = i;
		}
	}
	return index;
}

void realloc()
{
	data[start] = 0;
	int ii = start + 1;
	if(ii == cnt) ii = 0;
	while(val > 0)
	{
		data[ii]++;
		val--;
		ii++;
		if(ii == cnt) ii = 0;
	}
}

int main()
{
	readInput();

	cnt = data.size();
	history.emplace(makeKey());
	int answer1 = 0;
	while(true)
	{
		answer1++;
		start = getStartIndex();
		val = data[start];
		realloc();
		string key = makeKey();
		if(history.count(key) == 1) break;
		history.emplace(key);
	}
	cout << "PART1 answer = " << answer1 << endl;

	history.clear();
	history.emplace(makeKey());
	int answer2 = 0;
	while(true)
	{
		answer2++;
		start = getStartIndex();
		val = data[start];
		realloc();
		string key = makeKey();
		if(history.count(key) == 1) break;
		history.emplace(key);
	}
	cout << "PART2 answer = " << answer2 << endl;

	return 0;
}
