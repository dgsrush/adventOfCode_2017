#include<iostream>
#include<string>
#include<vector>
#include<set>
#include<map>
#include"ReadFile.h"
#include"StrUtils.h"

using std::cout;
using std::endl;
using std::string;
using std::vector;
using std::set;
using std::map;

class Program;
vector<Program> progs;
map<string, Program *> progsMap;

class Program
{
public:
	Program(string ss)
	{
		vector<string> ll;
		StrUtils::tokenize(ss, " ()->,", ll);
		name = ll[0];
		weight = std::stoi(ll[1]);
		for(int i = 2; i < ll.size(); i++)
			children.emplace(ll[i]);
		totalWeight = 0;
	}

	bool contains(Program &p)
	{
		if(children.count(p.name) == 1) return true;
		return false;
	}

	bool hasChildren() { return (children.size() != 0); }

	void print()
	{
		cout << name << " " << weight << " " << totalWeight << " -> ";
		for(string n : children)
			cout << n << "=" << progsMap[n]->weight << " ";
		cout << endl;
	}

	string name;
	int weight;
	int totalWeight;
	set<string> children;
};

void readInput()
{
	ReadFile inf("input.txt");
	//ReadFile inf("test_input.txt");
	string ss;
	while(inf.readLine(ss))
	{
		if(ss.empty()) continue;
		progs.emplace_back(ss);
	}
	inf.close();
	for(Program &p : progs)
		progsMap[p.name] = &p;
}

bool contained(Program &prog)
{
	bool ret = false;
	for(Program &p : progs)
	{
		if(p.contains(prog))
		{
			ret = true;
			break;
		}
	}
	return ret;
}

int calcTotalWeight(string parent)
{
	Program *p = progsMap[parent];
	int total = p->weight;
	if(p->hasChildren())
	{
		for(string child : p->children)
		{
			int w = calcTotalWeight(child);
			total += w;
		}
	}
	p->totalWeight = total;
	return total;
}

int answer2 = 0;

void part2(string parent, string pad, int diff)
{
	Program *p = progsMap[parent];

	if(p->hasChildren())
	{
		set<int> vset;
		map<int, int> vmap;
		for(string child : p->children)
		{
			int ww = progsMap[child]->totalWeight;
			vmap[ww]++;
			vset.emplace(ww);
		}

		set<int>::iterator it1 = vset.begin();
		set<int>::iterator it2 = vset.begin(); it2++;
		int newdiff = abs(*it1-*it2);
		int nw = progsMap[parent]->weight - diff;
		answer2 = nw;

		//cout << pad << parent << "  " << progsMap[parent]->totalWeight << " " << progsMap[parent]->weight << " " << nw << endl;

		for(string child : p->children)
		{
			int w = progsMap[child]->totalWeight;
			if(vmap[w] == 1)
				part2(child, pad + "  ", newdiff);
			//else
			//	cout << pad + "  " << child << " " << w << endl;
		}
	}
}

int main()
{
	readInput();

	string answer1 = "";
	for(Program &p : progs)
	{
		if(!contained(p))
		{
			answer1 = p.name;
			break;
		}
	}
	cout << "PART1 answer = " << answer1 << endl;

	//////////

	calcTotalWeight(answer1);
	part2(answer1, "", 0);
	cout << "PART2 answer = " << answer2 << endl;

	return 0;
}
