# Web Render
Simple Web rendering engine for d3m0n os

## Features
- [x] Basic HTML parsing and building into DOM tree
- [x] Basic HTML syntax matching & error report
	- [x] Autoclosing tags like `area`, `base`, `br`, `col`, `embed`, `hr`, `img`, `input`, `link`, `meta`, `source`, `track`, `wbr` and `param`
- [ ] All standard HTML 5 elements
	- [ ] All standard elements attributes handled
- [ ] Custom surfaces & direct framebuffer writes

To see all handled elements & attributes, see [docs](./docs/elements.md)

## Next step
- [ ] CSS support
- [ ] JS sandbox support


## Installation
### d3m0n os
This code is made to be included in d3m0n os's sdk, see [here](https://github.com/d3m0n-project/d3m0n_os/tree/main/compiler)
By cloning the original [d3m0n_os repository](https://github.com/d3m0n-project/d3m0n_os/) you will build&link this library into the built sdk.
If you want to test this library appart from d3m0n_os or d3m0n devices, see [Standalone Test below](#standalone-tests)

### Standalone tests
Simply run in your terminal
```bash
make
```
Usage:
```bash
./webrender file.html
```


## Ressources
- [whatwg.org html semantics docs](https://html.spec.whatwg.org/multipage/semantics.html)
- [whatwg.org dom documentation](https://html.spec.whatwg.org/multipage/dom.html)
- [Mozillia Developers](https://developer.mozilla.org/fr/docs/Web/HTML/)

## License
This project is released under MIT license, feel free to use this code
