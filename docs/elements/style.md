# `<style>`

Contains CSS rules applied to the document.

**Implemented:** [ ]

## Example

```html
<style media="screen" blocking="render">body { color: navy; }</style>
```

## Element-specific attributes

Attributes documented specifically for this element on MDN. General attributes are tracked in [general-attributes.md](../general-attributes.md).

| Implemented | Attribute | Description |
|---|---|---|
| [ ] | `blocking` | Space-separated list of operations blocked while critical stylesheet resources load; currently supports the render token. |
| [ ] | `media` | Media query controlling when the stylesheet applies. |
| [ ] | `nonce` | Cryptographic nonce used to authorize the inline stylesheet under Content Security Policy. |
| [ ] | `title` | Name of an alternative stylesheet set. |
| [ ] | `type` | Deprecated; only the empty string or text/css is permitted. |

## MDN

[MDN `<style>` reference](https://developer.mozilla.org/en-US/docs/Web/HTML/Reference/Elements/style)
