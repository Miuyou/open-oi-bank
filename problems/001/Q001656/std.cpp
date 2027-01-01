#include <bits/stdc++.h>
using namespace std;
int ans[1000010];
int main()
{
    int n, k = 0;
    string s;
    cin >> n >> s;
    for (int i = 0; i < n - 1; ++i)
        if (s[i] == '1')
        {
            ans[++k] = i + 1;
            s[i] = '0';
            s[i + 1] = s[i + 1] == '1' ? '0' : '1';
        }
    if (s[n - 1] == '1')
        cout << -1;
    else
    {
        cout << k << "\n";
        for (int i = 1; i <= k; ++i)
            printf("%d%c", ans[i], i == k ? '\n' : ' ');
    }
}
