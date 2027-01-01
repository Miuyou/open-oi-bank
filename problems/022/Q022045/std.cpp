#include <bits/stdc++.h>
using namespace std;
const int N = 400010;
int son[N][26], pass[N], finish[N], tot;
void change(const string &s, int d)
{
    int x = 0;
    pass[x] += d;
    for (char c : s)
    {
        int &v = son[x][c - 'a'];
        if (!v)
            v = ++tot;
        x = v;
        pass[x] += d;
    }
    finish[x] += d;
}
int query(const string &s)
{
    int x = 0, ans = 0;
    for (char c : s)
    {
        ans += finish[x];
        x = son[x][c - 'a'];
        if (!x)
            return ans;
    }
    return ans + pass[x];
}
int main()
{
    int n, q;
    cin >> n >> q;
    string s;
    while (n--)
    {
        cin >> s;
        change(s, 1);
    }
    while (q--)
    {
        cin >> s;
        cout << query(s) << "\n";
    }
}
