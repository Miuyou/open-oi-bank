#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n, m;
    cin >> n >> m;
    long long sum = 0, tail = 0, cnt = 1 % m;
    string a;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a;
        long long x = 0;
        for (char c : a)
            x = (x * 10 + c - '0') % m;
        if (i == 1)
            tail = x;
        else
        {
            sum = (2 * sum + tail) % m;
            tail = (cnt + tail) * x % m;
            cnt = 2 * cnt % m;
        }
    }
    cout << (sum + tail) % m;
}
