#include <bits/stdc++.h>
using namespace std;
char a[1000010];
int main()
{
    string s;
    cin >> s;
    int n = s.size(), t = 0;
    for (int i = 0; i < n; ++i)
    {
        if (t && s[i] == a[t])
            --t;
        else
            a[++t] = s[i];
        printf("%d%c", t, i + 1 == n ? '\n' : ' ');
    }
}
