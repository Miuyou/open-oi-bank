#include <bits/stdc++.h>
using namespace std;
string mul(const string &a, int k)
{
    if (!k)
        return "0";
    string c;
    long long t = 0;
    for (int i = (int)a.size() - 1; i >= 0; --i)
    {
        t += 1LL * (a[i] - '0') * k;
        c += '0' + t % 10;
        t /= 10;
    }
    while (t)
    {
        c += '0' + t % 10;
        t /= 10;
    }
    reverse(c.begin(), c.end());
    return c;
}
int main()
{
    string a;
    int k;
    cin >> a >> k;
    cout << mul(a, k);
}
