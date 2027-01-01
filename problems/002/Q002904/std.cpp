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
long long dc[N], dk[N], db[N];
void add(int l, int m, int r, int b)
{
    ++dc[l];
    --dc[m + 1];
    int p = r - (m - l);
    --dc[p];
    ++dc[r + 1];
    dk[l] -= 2;
    dk[r + 1] += 2;
    db[l] += b;
    db[r + 1] -= b;
}
int main()
{
    cin >> s;
    build();
    for (int i = 0; i < n; ++i)
    {
        add(i - d[i] + 1, i, i + d[i], 2 * i + 1);
        if (e[i])
            add(i - e[i], i - 1, i + e[i], 2 * i);
    }
    long long c = 0, k = 0, b = 0, num = 0, sum = 0;
    for (int i = 0; i < n; ++i)
    {
        c += dc[i];
        k += dk[i];
        b += db[i];
        num += c;
        sum += k * i + b;
        printf("%lld %lld\n", num, sum);
    }
}
