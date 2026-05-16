import html, os

with open('docs/sample_output.txt', 'r', encoding='utf-8') as f:
    raw = f.read()

escaped = html.escape(raw)

page = (
    '<!DOCTYPE html>\n'
    '<html><head><meta charset="UTF-8"><title>Algorithm Suite Output</title>\n'
    '<style>\n'
    'body{background:#1e1e2e;margin:0;padding:24px;font-family:"Courier New",monospace}\n'
    'h1{color:#cdd6f4;font-size:17px;font-family:sans-serif;margin-bottom:12px}\n'
    'pre{background:#181825;color:#cdd6f4;padding:24px;border-radius:10px;\n'
    '    font-size:12.5px;line-height:1.6;white-space:pre-wrap;word-break:break-all;\n'
    '    border:1px solid #313244;}\n'
    '</style></head>\n'
    '<body>\n'
    '<h1>Algorithm Suite &mdash; Program Output (47/47 tests passing)</h1>\n'
    '<pre>' + escaped + '</pre>\n'
    '</body></html>'
)

out = r'C:/Users/NAVEEN JM/.gemini/antigravity/brain/7b3831bb-db70-4420-afdc-2334e91240c6/browser/output.html'
os.makedirs(os.path.dirname(out), exist_ok=True)
with open(out, 'w', encoding='utf-8') as f:
    f.write(page)
print('Written:', out)
