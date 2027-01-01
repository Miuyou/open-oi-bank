#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n;
    string p, best;
    cin >> n >> p;
    int k = p.find('*'), cnt = 0;
    string a = p.substr(0, k), b = p.substr(k + 1);
    while (n--)
    {
        string s;
        cin >> s;
        if (s[0] == '.' && p[0] != '.')
            continue;
        if (s.size() < a.size() + b.size())
            continue;
        if (s.substr(0, a.size()) != a || s.substr(s.size() - b.size()) != b)
            continue;
        if (!cnt || s < best)
            best = s;
        ++cnt;
    }
    cout << cnt << ' ' << (cnt ? best : "NONE");
}
