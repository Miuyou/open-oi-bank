#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n, m, v = 0;
    string a, b;
    cin >> n >> m >> a >> b;
    for (char c : a)
        v ^= c - '0';
    for (char c : b)
        v ^= c - '0';
    if (v)
    {
        cout << -1;
        return 0;
    }
    for (int i = 0; i < n - 1; ++i)
    {
        cout << string(m - 1, '0') << a[i] << "\n";
        v ^= a[i] - '0';
    }
    cout << b.substr(0, m - 1) << (v ^ (b[m - 1] - '0'));
}
