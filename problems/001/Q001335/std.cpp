#include <bits/stdc++.h>
using namespace std;
const int N = 200005;
char s[N];
struct Pos
{
    int col, id;
} ans[N];

int main()
{
    int q;
    cin >> s >> q;
    char *p = s, *w = s, *start = s;
    int col = 1;
    while (*p)
    {
        int i = p - s + 1, id = w - start + 1;
        if (*p == '#' && p[1] == '#')
        {
            ans[i] = ans[i + 1] = {col, id};
            *w++ = '#';
            p += 2;
        }
        else if (*p == '#')
        {
            ans[i] = {col, 0};
            ++p;
            *w++ = 0;
            ++col;
            start = w;
        }
        else
        {
            ans[i] = {col, id};
            *w++ = *p++;
        }
    }
    *w = 0;
    while (q--)
    {
        int i;
        cin >> i;
        cout << ans[i].col << ' ' << ans[i].id << '\n';
    }
}
