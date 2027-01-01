#include <bits/stdc++.h>
using namespace std;
string s;
long long B, M;
bool check(long long b)
{
    long long x = 0;
    for (char c : s)
    {
        int d = c - '0';
        if (d > M || x > (M - d) / b)
            return false;
        x = x * b + d;
    }
    return true;
}
int main()
{
    cin >> s >> B >> M;
    long long t = 2;
    for (char c : s)
        t = max(t, c - '0' + 1LL);
    if (t > B || !check(t))
    {
        cout << 0;
        return 0;
    }
    long long l = t, r = B;
    while (l < r)
    {
        long long m = (l + r + 1) / 2;
        if (check(m))
            l = m;
        else
            r = m - 1;
    }
    cout << l - t + 1;
}
