#include <bits/stdc++.h>
using namespace std;
string s, seen;
int pos, cnt;
int read(bool run)
{
    char c = s[pos++];
    if (c == '0' || c == '1')
    {
        seen += run ? '1' : '0';
        return c - '0';
    }
    if (c == 'N')
        return !read(run);
    int x = read(run);
    bool stop = (c == 'A' && !x) || (c == 'O' && x);
    if (run && stop)
        ++cnt;
    int y = read(run && !stop);
    return stop ? x : y;
}
int main()
{
    cin >> s;
    int ans = read(true);
    cout << ans << " " << cnt << "\n"
         << seen;
}
