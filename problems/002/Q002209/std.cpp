#include <bits/stdc++.h>
using namespace std;
string mul(string a, string b)
{
    int n = a.size(), m = b.size();
    reverse(a.begin(), a.end());
    reverse(b.begin(), b.end());
    vector<int> c(n + m);
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < m; ++j)
            c[i + j] += (a[i] - '0') * (b[j] - '0');
    for (int i = 0; i < n + m - 1; ++i)
    {
        c[i + 1] += c[i] / 10;
        c[i] %= 10;
    }
    while (c.size() > 1 && !c.back())
        c.pop_back();
    string s;
    for (int i = (int)c.size() - 1; i >= 0; --i)
        s += '0' + c[i];
    return s;
}
int main()
{
    string a, b;
    cin >> a >> b;
    cout << mul(a, b);
}
