#include <bits/stdc++.h>
using namespace std;
int pos[1 << 19];
string a[1 << 19];
long long sum[1 << 19];
int main()
{
    int n;
    long long t;
    string s, rule;
    cin >> n >> t >> s >> rule;
    fill(pos, pos + (1 << n), -1);
    long long cost = 0;
    for (int i = 0;; ++i)
    {
        if (t == i)
        {
            cout << s << "\n"
                 << cost;
            break;
        }
        int x = 0;
        for (char c : s)
            x = x * 2 + c - '0';
        if (pos[x] != -1)
        {
            int l = pos[x], p = i - l;
            long long q = (t - l) / p;
            int j = l + (t - l) % p;
            cout << a[j] << "\n"
                 << sum[j] + q * (cost - sum[l]);
            break;
        }
        pos[x] = i;
        a[i] = s;
        sum[i] = cost;
        string b = s;
        for (int j = 0; j < n; ++j)
        {
            int v = 4 * (s[(j + n - 1) % n] - '0') + 2 * (s[j] - '0') + s[(j + 1) % n] - '0';
            b[j] = rule[v];
            cost += b[j] - '0';
        }
        s.swap(b);
    }
}
