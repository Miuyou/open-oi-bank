#include <bits/stdc++.h>
using namespace std;
vector<string> split(string s)
{
    for (char &c : s)
        if (c == '_' || c == '#')
            c = ' ';
    istringstream in(s);
    vector<string> v;
    string t;
    while (in >> t)
        v.push_back(t);
    return v;
}
int main()
{
    string a, b;
    cin >> a >> b;
    if (a == b)
        cout << "SAME";
    else if (split(a) == split(b))
        cout << "SPACE";
    else
        cout << "DIFF";
}
