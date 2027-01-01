#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n;
    long long t;
    string s;
    cin >> n >> t >> s;
    vector<int> f(n), g(n);
    for (int &x : f)
    {
        cin >> x;
        --x;
    }
    string a(n, '0');
    while (t)
    {
        if (t & 1)
        {
            for (int i = 0; i < n; ++i)
                a[i] = s[i] == s[f[i]] ? '0' : '1';
            swap(s, a);
        }
        for (int i = 0; i < n; ++i)
            g[i] = f[f[i]];
        swap(f, g);
        t >>= 1;
    }
    cout << s;
}
