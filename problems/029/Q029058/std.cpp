#include <bits/stdc++.h>
using namespace std;
const int N = 500000 + 10;
char s[N];
int f[N], cnt[N];
int extend(int j, int i)
{
    while (j && s[j + 1] != s[i])
        j = f[j];
    if (s[j + 1] == s[i])
        ++j;
    return j;
}
int main()
{
    cin >> (s + 1);
    int n = int(strlen(s + 1));
    cnt[1] = 1;
    puts("0 0");
    int j = 0, run = 0;
    for (int i = 2; i <= n; ++i)
    {
        f[i] = extend(f[i - 1], i);
        cnt[i] = cnt[f[i]] + 1;
        int old = j;
        j = extend(j, i);
        while (2 * j > i)
            j = f[j];
        if (!j)
            run = 0;
        else if (j == old + 1)
            ++run;
        else
            run = 1;
        printf("%d %d\n", cnt[j], run);
    }
}
