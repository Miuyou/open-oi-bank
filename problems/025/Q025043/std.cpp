#include <bits/stdc++.h>
using namespace std;
const int N = 500000 + 10;
int n, d = 1, f[N];
string s;

int best()
{
    int m = n / d, i = 0, j = 1, k = 0;
    while (i < m && j < m && k < m)
    {
        int x = (i + k) % m * d, y = (j + k) % m * d;
        int c = s.compare(x, d, s, y, d);
        if (!c)
        {
            ++k;
            continue;
        }
        if (c > 0)
        {
            i += k + 1;
            if (i == j)
                ++i;
        }
        else
        {
            j += k + 1;
            if (i == j)
                ++j;
        }
        k = 0;
    }
    return min(i, j) * d;
}

int period()
{
    for (int i = 1, j = 0; i < n; ++i)
    {
        while (j && s[i] != s[j])
            j = f[j - 1];
        if (s[i] == s[j])
            ++j;
        f[i] = j;
    }
    int t = n - f[n - 1];
    return n % t ? n : t;
}

int main()
{
    int h, a = 0;
    cin >> h >> n;
    while (h--)
    {
        cin >> s;
        rotate(s.begin(), s.begin() + a, s.end());
        a += best();
        d = lcm(d, period());
        a %= d;
        cout << a << " " << n / d << '\n';
    }
}
