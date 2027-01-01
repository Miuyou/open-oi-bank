"""校验三件稿，生成离线网页和可选静态目录。"""
import base64
import gzip
import hashlib
import json
from pathlib import Path
import re
import tempfile

if __package__:
    from .site_build import build_site, json_text, mirrors, render, landing, notices
else:
    from site_build import build_site, json_text, mirrors, render, landing, notices

WEB = Path(__file__).resolve().parent
ROOT = WEB.parent
KATEX = WEB / "vendor/katex"


def check(test, message):
    if not test:
        raise ValueError(message)


def encoded(raw):
    return base64.b64encode(raw).decode("ascii")


def packed(obj):
    raw = json.dumps(obj, ensure_ascii=False, separators=(",", ":")).encode()
    return encoded(gzip.compress(raw, compresslevel=6, mtime=0))


def source(card, root=ROOT):
    q = card["id"]
    check(re.fullmatch(r"Q\d{6}", q) and card["folder"] == f"problems/{q[1:4]}/{q}", q)
    hashes, files = [], []
    for key, name in zip(("statement", "editorial", "reference"), ("题面.md", "题解.md", "std.cpp")):
        body = (root / card["folder"] / name).read_bytes()
        digest = hashlib.sha256(body).hexdigest()
        check(digest == card[key + "_sha256"], f"{q} 的 {name} 已变化，请复核题卡")
        hashes.append(digest)
        files.append(body.decode("utf8"))
    text, editorial, code = files
    solution, marker, block = editorial.partition("\n\n## 参考代码\n\n")
    check(marker and block == "```cpp\n" + code + "```\n", f"{q} 附码与标程不同")
    return hashlib.sha256("".join(hashes).encode()).hexdigest(), [text, solution, code]


def katex_css():
    css = (KATEX / "katex.min.css").read_text()
    def font(match):
        data = encoded((KATEX / match[1]).read_bytes())
        return 'src:url(data:font/woff2;base64,' + data + ') format("woff2")'
    css = re.sub(r"src:url\((fonts/[\w-]+\.woff2)\)[^}]+", font, css)
    check("url(fonts/" not in css, "遗漏离线字体")
    return css


def render_reader(output, index, pages, site=None):
    # 全文按主知识点压缩。正文和题解不直接插入 HTML，打开一题时再解压。
    config = {"mode": "local", "scope": index.get("scope", "internal_only"), "mirrors": mirrors(WEB), "home": landing(index)}
    html = render(WEB, {
        "CSP": "default-src 'none'; script-src 'unsafe-inline'; style-src 'unsafe-inline'; "
               "font-src data:; img-src data:; base-uri 'none'; form-action 'none'",
        "KATEX_CSS": katex_css(),
        "STYLE": (WEB / "style.css").read_text(encoding="utf-8"),
        "KATEX_LICENSE": notices(WEB),
        "DISTRIBUTION": json_text(config),
        "INDEX": packed(index),
        "CHAPTERS": json_text(pages),
        "SCRIPTS": "<script>" + (KATEX / "katex.min.js").read_text(encoding="utf-8") +
                   "</script>\n<script>" + (WEB / "app.js").read_text(encoding="utf-8") + "</script>",
    })
    output.parent.mkdir(parents=True, exist_ok=True)
    if output.exists():
        check("<!-- oi-bank-generated -->" in output.read_text(encoding="utf8")[:100],
              "目标不是此前的生成文件")
    if site is not None:
        if output.resolve().is_relative_to(site.resolve()):
            raise ValueError("离线文件应放在站点候选目录之外")
        build_site(site, WEB, index, pages)
    with tempfile.NamedTemporaryFile(dir=output.parent, delete=False) as tmp:
        tmp.write(html.encode("utf8"))
    path = Path(tmp.name)
    path.chmod(0o644)
    path.replace(output)
    print(output, output.stat().st_size, "bytes")
