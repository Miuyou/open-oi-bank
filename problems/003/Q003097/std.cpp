#include <bits/stdc++.h>
using namespace std;
int f[1000010];
int main()
{
    string s;
    cin >> s;
    int n = s.size(), h = 0, low = 0, cnt = 0;
    for (char c : s)
    {
        if (h < low)
            low = h, cnt = 0;
        if (h == low)
            ++cnt;
        h += c == '(' ? 1 : -1;
    }
    if (h)
    {
        cout << "0 0\n";
        return 0;
    }
    for (int i = 1; i < n; ++i)
    {
        int j = f[i - 1];
        while (j && s[i] != s[j])
            j = f[j - 1];
        f[i] = j + (s[i] == s[j]);
    }
    int p = n - f[n - 1];
    if (n % p)
        p = n;
    cout << cnt << " " << cnt / (n / p) << "\n";
}
