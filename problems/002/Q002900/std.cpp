#include <bits/stdc++.h>
using namespace std;
const int N = 500000 + 10;
int d[N], e[N], n;
string s;
void build()
{
    n = s.size();
    for (int i = 0, l = 0, r = -1; i < n; ++i)
    {
        int k = i > r ? 1 : min(d[l + r - i], r - i + 1);
        while (i - k >= 0 && i + k < n && s[i - k] == s[i + k])
            k++;
        d[i] = k;
        if (i + k - 1 > r)
        {
            l = i - k + 1;
            r = i + k - 1;
        }
    }
    for (int i = 0, l = 0, r = -1; i < n; ++i)
    {
        int k = i > r ? 0 : min(e[l + r - i + 1], r - i + 1);
        while (i - k - 1 >= 0 && i + k < n && s[i - k - 1] == s[i + k])
            k++;
        e[i] = k;
        if (i + k - 1 > r)
        {
            l = i - k;
            r = i + k - 1;
        }
    }
}
void update(int l, int r, int &x, int &y)
{
    if (!l)
        x = max(x, r + 1);
    if (r == n - 1)
        y = max(y, n - l);
}
int main()
{
    cin >> s;
    build();
    int x = 0, y = 0;
    for (int i = 0; i < n; ++i)
    {
        update(i - d[i] + 1, i + d[i] - 1, x, y);
        if (e[i])
            update(i - e[i], i + e[i] - 1, x, y);
    }
    string t = s;
    reverse(t.begin(), t.end());
    string a = t.substr(0, n - x) + s;
    string b = s + t.substr(y);
    if (a.size() > b.size() || (a.size() == b.size() && a > b))
        a = b;
    cout << a.size() - n << "\n"
         << a;
}
