#include <bits/stdc++.h>
using namespace std;
char s[105], a[105];
int main()
{
    int n, k, pos = 0, cnt = 0;
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
    {
        cin >> s;
        if ((int)strlen(s) > k)
            s[k] = '\0';
        if (!pos || strcmp(s, a) < 0)
        {
            strcpy(a, s);
            cnt = 1;
            pos = i;
        }
        else if (!strcmp(s, a))
            cnt++;
    }
    cout << pos << " " << cnt;
}
