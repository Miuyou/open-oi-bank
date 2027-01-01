#include <bits/stdc++.h>
using namespace std;
const int N = 1000000 + 10;
int f[N], len[N], top;
char a[N];
string s, p;
int main()
{
    cin >> s >> p;
    int m = p.size();
    for (int i = 1, j = 0; i < m; ++i)
    {
        while (j && p[i] != p[j])
            j = f[j];
        if (p[i] == p[j])
            j++;
        f[i + 1] = j;
    }
    for (char c : s)
    {
        int j = len[top];
        while (j && c != p[j])
            j = f[j];
        if (c == p[j])
            j++;
        a[++top] = c;
        len[top] = j;
        if (j == m)
            top -= m;
    }
    if (!top)
        cout << "EMPTY";
    else
        for (int i = 1; i <= top; ++i)
            cout << a[i];
}
