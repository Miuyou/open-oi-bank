#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int l[N], r[N], st[N], p[N];
char s[N];
void print(int x, int fa, bool right)
{
    bool flag = p[x] < p[fa] || (right && p[x] == p[fa]);
    if (flag)
        putchar('(');
    if (l[x])
        print(l[x], x, 0);
    putchar(s[x]);
    if (r[x])
        print(r[x], x, 1);
    if (flag)
        putchar(')');
}
int main()
{
    cin >> (s + 1);
    int top = 0;
    for (int i = 1; s[i]; ++i)
    {
        if (s[i] >= 'a' && s[i] <= 'z')
            p[i] = 3;
        else
        {
            p[i] = (s[i] == '+' || s[i] == '-') ? 1 : 2;
            r[i] = st[top--];
            l[i] = st[top--];
        }
        st[++top] = i;
    }
    print(st[top], 0, 0);
}
