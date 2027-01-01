#include <bits/stdc++.h>
using namespace std;
const int N = 1000010;
int t, len[N];
char a[N];
void push(char c, int k)
{
    if (!k)
        return;
    if (t && a[t] == c)
        len[t] += k;
    else
    {
        a[++t] = c;
        len[t] = k;
    }
}
int main()
{
    int n, q;
    string s, op;
    cin >> n >> q >> s >> op;
    for (int i = n - 1; i >= 0; --i)
        push(s[i], 1);
    long long ans = 0;
    for (char x : op)
    {
        char c = x == '+' ? '1' : '0';
        int k = 0;
        if (a[t] == c)
            k = len[t--];
        ans += k;
        if (t)
        {
            if (--len[t] == 0)
                t--;
            push(c, 1);
            ans++;
        }
        push(c == '0' ? '1' : '0', k);
    }
    cout << ans << "\n";
    while (t)
    {
        cout << string(len[t], a[t]);
        t--;
    }
}
