#include <bits/stdc++.h>
using namespace std;
int main()
{
    string s;
    long long sum = 0;
    bool have = false;
    while (cin >> s)
    {
        if (s == "#")
        {
            if (have)
                cout << sum << '\n';
            have = false;
            sum = 0;
        }
        else
        {
            sum += stoi(s);
            have = true;
        }
    }
    if (have)
        cout << sum << '\n';
}
