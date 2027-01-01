#include <bits/stdc++.h>
using namespace std;
const int N = 1000000 + 10;
char s[N];
struct Group
{
    int p, k, l, r;
} a[N];

int main()
{
    cin >> (s + 1);
    int n = strlen(s + 1), cnt = 0;
    for (int i = 1; i <= n;)
    {
        int j = i + 1, p = 1;
        while (j <= n && s[j] >= s[j - p])
        {
            if (s[j] > s[j - p])
                p = j - i + 1;
            ++j;
        }
        int k = (j - i) / p, l = i, r = i + k * p - 1;
        while (l > 1 && s[l - 1] == s[l - 1 + p])
            --l;
        while (r < n && s[r + 1] == s[r + 1 - p])
            ++r;
        a[++cnt] = {p, k, l, r};
        i += k * p;
    }
    printf("%d\n", cnt);
    for (int i = 1; i <= cnt; ++i)
    {
        Group x = a[i];
        printf("%d %d %d %d\n", x.p, x.k, x.l, x.r);
    }
}
