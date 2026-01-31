# Windows 11

![Screenshot](./screenshots/win11.png)

## Accessibility

- Keyboard navigation: Works
- Unicode support: Works
- Screen reader support: Works (Tested with Narrator)
- Touch compatibility: Untested
- Gamepad compatibility: None

## Resource Usage / Start-up Time

Measured on an ASUS TUF Gaming F15 FX506HM with Windows 11.

- Size of executable: 105,5KiB
- Ram Usage: 1,3MiB
- Startup time: 47ms (Measured with https://github.com/Trinity2019/WinWordStartupTime/)

# Development Experience

This is based of the C++ desktop application template of Visual Studio 2026. It already included
the things not required by the template, like the menu bar and about dialog, came from there.

Unfortunately, that template is extremely barebones. Most of the tutorials for this API seem to be
either very limited or stuck in books (Some of which can luckily be found on archive.org).

The MSDN documentation describes the API, but isn't great at explaining its idiosyncrasies and how
to use it correctly. E.g. handling tab navigation was more difficult to figure out than it should
be, and probably could be showcased in template that actually contains components.

There is a tool for visually designing dialogs, but seemingly not the main window. Also tools for
designing menubars, for some reason.

But as always with Windows, if you look hard enough, you will find people who have asked and
answered basically any question you can have.

# Compatibility

By default, the template configures your application to run under the current major version of
windows.

I believe this project should allow usage as far back as NT4, but I haven't tested it yet. Maybe
that requires extra compiler configuration.

The API should in theory allow compatibility back to Windows 95, but current compilers don't seem
to support that. Visual Studio 2003 seems to be the last one that could compile to 95.
