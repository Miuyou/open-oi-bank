#include <bits/stdc++.h>
using namespace std;
const int N = 1000000 + 10;
int a[N], f[N];
int main()
{
    string s;
    cin >> s;
    int top = 0, n = s.size();
    long long ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        char c = s[i - 1];
        if (c == '(' || c == '[')
            a[++top] = i;
        else if (top && s[a[top] - 1] == (c == ')' ? '(' : '['))
        {
            int j = a[top--];
            f[i] = f[j - 1] + 1;
            ans += f[i];
        }
        else
            top = 0;
    }
    cout << ans;
}
