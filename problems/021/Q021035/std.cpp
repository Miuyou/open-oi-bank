#include <bits/stdc++.h>
using namespace std;
const int N = 510;
int n, m;
string a[N];
void slide(char c)
{
    bool row = c == 'L' || c == 'R';
    int len = row ? m : n;
    int d = c == 'L' || c == 'U' ? 1 : -1;
    int start = d == 1 ? 0 : len - 1;
    for (int i = 0; i < (row ? n : m); ++i)
    {
        int p = start;
        for (int j = start; j >= 0 && j < len; j += d)
        {
            char &x = row ? a[i][j] : a[j][i];
            if (x == '#')
                p = j + d;
            else if (x != '.')
            {
                char &y = row ? a[i][p] : a[p][i];
                swap(x, y);
                p += d;
            }
        }
    }
}
int main()
{
    int q;
    cin >> n >> m >> q;
    for (int i = 0; i < n; ++i)
        cin >> a[i];
    string s;
    cin >> s;
    for (char c : s)
        slide(c);
    for (int i = 0; i < n; ++i)
        cout << a[i] << "\n";
}
