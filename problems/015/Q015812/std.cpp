#include <bits/stdc++.h>
using namespace std;
int main()
{
    vector<int> a;
    for (int i = 1; i < 100; ++i)
        a.push_back(i);
    for (int i = 100; i < 1000; ++i)
    {
        int x = i, v = i % 10, d = v - i / 10 % 10;
        int c = d - (i / 10 % 10 - i / 100);
        for (int j = 3; j <= 9; ++j)
        {
            a.push_back(x);
            if (j == 9)
                break;
            d += c;
            v += d;
            if (v < 0 || v > 9)
                break;
            x = x * 10 + v;
        }
    }
    sort(a.begin(), a.end());
    int n = a.size();
    vector<long long> s(n + 1);
    for (int i = 0; i < n; ++i)
        s[i + 1] = s[i] + a[i];
    int q;
    cin >> q;
    while (q--)
    {
        int l, r;
        cin >> l >> r;
        int x = lower_bound(a.begin(), a.end(), l) - a.begin();
        int y = upper_bound(a.begin(), a.end(), r) - a.begin();
        cout << y - x << " " << s[y] - s[x] << "\n";
    }
}
