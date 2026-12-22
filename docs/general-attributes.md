# HTML global attributes

This reference follows the [MDN global attributes list](https://developer.mozilla.org/fr/docs/Web/HTML/Reference/Global_attributes). Checked means this renderer currently implements the attribute's behavior. `aria-*`, event-handler attributes, and `xml:lang`/`xml:base` are listed as MDN groups.

| Handled | Attribute | Description |
|---|---|---|
| [ ] | `accesskey` | Suggests a keyboard shortcut for the element. |
| [ ] | `anchor` | Associates a positioned element with an anchor element for anchor positioning. |
| [ ] | `autocapitalize` | Controls automatic capitalization of entered text. |
| [ ] | `autocorrect` | Controls automatic spelling correction for editable text. |
| [ ] | `autofocus` | Requests focus when the page or containing dialog is shown. |
| [ ] | `class` | Assigns space-separated class names for selection and styling. |
| [ ] | `contenteditable` | Indicates whether the element's content can be edited. |
| [ ] | `data-*` | Stores custom data on an element for scripts. |
| [ ] | `dir` | Sets text direction: left-to-right, right-to-left, or automatic. |
| [ ] | `draggable` | Indicates whether the element can be dragged. |
| [ ] | `enterkeyhint` | Suggests the label or icon for a virtual keyboard's Enter key. |
| [ ] | `exportparts` | Exposes shadow-tree parts to an outer tree. |
| [x] | `hidden` | Hides an element from rendering. |
| [ ] | `id` | Assigns a unique identifier to the element. |
| [ ] | `inert` | Prevents user interaction and focus within the element's subtree. |
| [ ] | `inputmode` | Suggests a virtual keyboard configuration for text input. |
| [ ] | `is` | Identifies a customized built-in element type. |
| [ ] | `itemid` | Provides a global identifier for a microdata item. |
| [ ] | `itemprop` | Assigns a microdata property to an element. |
| [ ] | `itemref` | References additional elements belonging to a microdata item. |
| [ ] | `itemscope` | Declares a microdata item scope. |
| [ ] | `itemtype` | Specifies the vocabulary used to describe a microdata item. |
| [ ] | `lang` | Specifies the language of the element's content and text. |
| [ ] | `nonce` | Provides a nonce used by Content Security Policy. |
| [ ] | `part` | Names shadow-tree parts that can be styled from outside. |
| [x] | `popover` | Declares a popover; this renderer suppresses closed popovers. |
| [ ] | `role` | Gives the element an accessibility role. |
| [ ] | `slot` | Assigns the element to a named slot in a shadow tree. |
| [ ] | `spellcheck` | Indicates whether the element's text can be spell-checked. |
| [x] | `style` | Supports inline `display:none` and `visibility:hidden` suppression. Other style declarations are not handled here. |
| [ ] | `tabindex` | Controls focusability and sequential keyboard navigation order. |
| [ ] | `title` | Provides advisory information, often shown as a tooltip. |
| [ ] | `translate` | Indicates whether text and attribute values should be translated. |
| [ ] | `virtualkeyboardpolicy` | Controls automatic display of the virtual keyboard for editable content. |
| [ ] | `writingsuggestions` | Enables or disables writing suggestions for editable text. |
| [ ] | `aria-*` | Accessibility states and properties used by assistive technologies. |
| [ ] | `xml:lang` | Legacy language attribute retained for compatibility; `lang` takes precedence. |
| [ ] | `xml:base` | Legacy base-URL attribute retained for compatibility. |

## Global event-handler attributes

MDN also lists these event-handler attributes as global. They are accepted as DOM attributes but no script/event execution is implemented, so none are checked.

| Handled | Attribute | Description |
|---|---|---|
| [ ] | `onabort` | Handles an abort event. |
| [ ] | `onanimationcancel` | Handles a canceled animation event. |
| [ ] | `onanimationend` | Handles an animation completion event. |
| [ ] | `onanimationiteration` | Handles an animation iteration event. |
| [ ] | `onanimationstart` | Handles an animation start event. |
| [ ] | `onauxclick` | Handles a non-primary pointer click. |
| [ ] | `onbeforeinput` | Handles an imminent input change. |
| [ ] | `onbeforematch` | Handles an element becoming relevant to a find-in-page match. |
| [ ] | `onbeforetoggle` | Handles a popover or dialog state change before it occurs. |
| [ ] | `onblur` | Handles loss of focus. |
| [ ] | `oncancel` | Handles a cancellation event. |
| [ ] | `oncanplay` | Handles media becoming ready to play. |
| [ ] | `oncanplaythrough` | Handles media being expected to play through without buffering. |
| [ ] | `onchange` | Handles a committed value change. |
| [ ] | `onclick` | Handles a pointer click. |
| [ ] | `onclose` | Handles a dialog or other close event. |
| [ ] | `oncommand` | Handles a command event. |
| [ ] | `oncontentvisibilityautostatechange` | Handles an automatic content-visibility state change. |
| [ ] | `oncontextlost` | Handles loss of a rendering context. |
| [ ] | `oncontextmenu` | Handles a context-menu request. |
| [ ] | `oncontextrestored` | Handles restoration of a rendering context. |
| [ ] | `oncopy` | Handles copying selected content. |
| [ ] | `oncuechange` | Handles a timed-text cue change. |
| [ ] | `oncut` | Handles cutting selected content. |
| [ ] | `ondblclick` | Handles a double click. |
| [ ] | `ondrag` | Handles an ongoing drag. |
| [ ] | `ondragend` | Handles the end of a drag. |
| [ ] | `ondragenter` | Handles a dragged item entering a target. |
| [ ] | `ondragleave` | Handles a dragged item leaving a target. |
| [ ] | `ondragover` | Handles a dragged item moving over a target. |
| [ ] | `ondragstart` | Handles the start of a drag. |
| [ ] | `ondrop` | Handles a dragged item being dropped. |
| [ ] | `ondurationchange` | Handles a media duration change. |
| [ ] | `onemptied` | Handles media becoming empty. |
| [ ] | `onended` | Handles media playback ending. |
| [ ] | `onerror` | Handles an error event. |
| [ ] | `onfocus` | Handles gaining focus. |
| [ ] | `onfocusin` | Handles focus entering an element or subtree. |
| [ ] | `onfocusout` | Handles focus leaving an element or subtree. |
| [ ] | `onformdata` | Handles form data construction. |
| [ ] | `onfullscreenchange` | Handles a fullscreen state change. |
| [ ] | `onfullscreenerror` | Handles a fullscreen error. |
| [ ] | `ongesturechange` | Handles a gesture change. |
| [ ] | `ongestureend` | Handles the end of a gesture. |
| [ ] | `ongesturestart` | Handles the start of a gesture. |
| [ ] | `ongotpointercapture` | Handles pointer capture being acquired. |
| [ ] | `oninput` | Handles user-driven input. |
| [ ] | `oninvalid` | Handles a form control failing validation. |
| [ ] | `onkeydown` | Handles a key being pressed. |
| [ ] | `onkeypress` | Handles a key press (legacy). |
| [ ] | `onkeyup` | Handles a key being released. |
| [ ] | `onload` | Handles successful resource loading. |
| [ ] | `onloadeddata` | Handles media data becoming available. |
| [ ] | `onloadedmetadata` | Handles media metadata becoming available. |
| [ ] | `onloadstart` | Handles the start of resource loading. |
| [ ] | `onlostpointercapture` | Handles pointer capture being lost. |
| [ ] | `onmousedown` | Handles a pointer button press. |
| [ ] | `onmouseenter` | Handles a pointer entering an element. |
| [ ] | `onmouseleave` | Handles a pointer leaving an element. |
| [ ] | `onmousemove` | Handles pointer movement over an element. |
| [ ] | `onmouseout` | Handles a pointer leaving an element or descendant. |
| [ ] | `onmouseover` | Handles a pointer entering an element or descendant. |
| [ ] | `onmouseup` | Handles a pointer button release. |
| [ ] | `onmousewheel` | Handles a legacy mouse-wheel event. |
| [ ] | `onpaste` | Handles pasted content. |
| [ ] | `onpause` | Handles media pausing. |
| [ ] | `onplay` | Handles a request to begin media playback. |
| [ ] | `onplaying` | Handles media playback starting or resuming. |
| [ ] | `onpointercancel` | Handles a pointer interaction being canceled. |
| [ ] | `onpointerdown` | Handles a pointer press. |
| [ ] | `onpointerenter` | Handles a pointer entering an element. |
| [ ] | `onpointerleave` | Handles a pointer leaving an element. |
| [ ] | `onpointermove` | Handles pointer movement. |
| [ ] | `onpointerout` | Handles a pointer leaving an element or descendant. |
| [ ] | `onpointerover` | Handles a pointer entering an element or descendant. |
| [ ] | `onpointerrawupdate` | Handles an unfiltered pointer update. |
| [ ] | `onpointerup` | Handles a pointer release. |
| [ ] | `onprogress` | Handles resource loading progress. |
| [ ] | `onratechange` | Handles a media playback-rate change. |
| [ ] | `onreset` | Handles a form reset. |
| [ ] | `onresize` | Handles a resize event. |
| [ ] | `onscroll` | Handles scrolling. |
| [ ] | `onscrollend` | Handles scrolling finishing. |
| [ ] | `onscrollsnapchange` | Handles a scroll snap target change. |
| [ ] | `onscrollsnapchanging` | Handles an anticipated scroll snap target change. |
| [ ] | `onsecuritypolicyviolation` | Handles a Content Security Policy violation. |
| [ ] | `onseeked` | Handles media seeking finishing. |
| [ ] | `onseeking` | Handles media seeking starting. |
| [ ] | `onselect` | Handles text selection. |
| [ ] | `onselectionchange` | Handles a selection change. |
| [ ] | `onselectstart` | Handles selection starting. |
| [ ] | `onslotchange` | Handles a slot's assigned nodes changing. |
| [ ] | `onstalled` | Handles resource loading stalling. |
| [ ] | `onsubmit` | Handles form submission. |
| [ ] | `onsuspend` | Handles resource loading being suspended. |
| [ ] | `ontimeupdate` | Handles a media playback position update. |
| [ ] | `ontoggle` | Handles a popover, dialog, or disclosure toggle. |
| [ ] | `ontouchcancel` | Handles a touch interaction being canceled. |
| [ ] | `ontouchend` | Handles a touch ending. |
| [ ] | `ontouchmove` | Handles touch movement. |
| [ ] | `ontouchstart` | Handles a touch starting. |
| [ ] | `ontransitioncancel` | Handles a canceled transition. |
| [ ] | `ontransitionend` | Handles a completed transition. |
| [ ] | `ontransitionrun` | Handles a transition starting. |
| [ ] | `ontransitionstart` | Handles a transition beginning its active phase. |
| [ ] | `onvolumechange` | Handles a media volume or mute change. |
| [ ] | `onwaiting` | Handles media playback waiting for data. |
| [ ] | `onwebkitmouseforcechanged` | Handles a change in the nonstandard WebKit mouse-force value. |
| [ ] | `onwebkitmouseforcedown` | Handles a nonstandard WebKit force-click threshold being reached. |
| [ ] | `onwebkitmouseforceup` | Handles a nonstandard WebKit force-click threshold being released. |
| [ ] | `onwebkitmouseforcewillbegin` | Handles a nonstandard WebKit force interaction beginning. |
| [ ] | `onwheel` | Handles a wheel or trackpad scroll event. |
