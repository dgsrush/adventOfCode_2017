#include<iostream>
#include<string>
#include<vector>
#include"ReadFile.h"
#include"StrUtils.h"

using std::cout;
using std::endl;
using std::string;
using std::vector;

vector<int> data;

void readInput()
{
	data.clear();
	ReadFile inf("input.txt");
	//ReadFile inf("test_input.txt");
	string ss;
	while(inf.readLine(ss))
	{
		if(ss.empty()) continue;
		data.push_back(std::stoi(ss));
	}
	inf.close();
}

int main()
{
	readInput();
	int answer1 = 0;
	int index = 0;
	while(true)
	{
		int j = data[index];
		data[index]++;
		index += j;
		answer1++;
		if(index >= data.size()) break;
	}
	cout << "PART1 answer = " << answer1 << endl;

	/////

	readInput();
	int answer2 = 0;
	index = 0;
	while(true)
	{
		int j = data[index];
		if(j > 2)
			data[index]--;
		else
			data[index]++;
		index += j;
		answer2++;
		if(index >= data.size()) break;
	}
	cout << "PART2 answer = " << answer2 << endl;

	return 0;
}
