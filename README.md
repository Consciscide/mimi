# mimi (Minimal Immediate Mode Interface)

### What is mimi, and who is it for?
- mimi is a SDL3 based Immediate Mode GUI library written in c.
- mimi isn't for everyone, it is more for people who just want a simple/minimal GUI library that just works.

### Features
- Custom Font Support
- Custom Theme Support
- Optional Preset Dimensions/Alignments
- Keyboard Navigation

### What mimi doesn't have
- Context Alignment
- Mouse Navigation

### Simple mimi example
<img width="958" height="528" alt="image" src="https://github.com/user-attachments/assets/b2351b0e-512a-42c8-8568-b783646ccab5" />

    Vector2 windowCenter          = {brain->windowWidth * 0.5f, brain->windowHeight * 0.5f};
    Vector2 cursorInitialPosition = {windowCenter.x, windowCenter.y - 128.0f};

    MimiRefreshActiveWidgets();

    MimiBegin(brain->renderer, &cursorInitialPosition, defaultFont, NULL);
    {
        MimiText("Example Program", NULL, NULL, NULL);
        MimiText("(Press arrow keys to navigate)", NULL, NULL, NULL);
        MimiSpacing(NULL);
        MimiSpacing(NULL);

        static unsigned int submenu = 0;
        MimiCheckbox("I'm a checkbox!", &submenu, NULL, NULL, NULL, NULL);

        mimiActiveContext->cursor.y -= mimiFallbackWidgetDimensions.y;
        mimiActiveContext->cursor.x +=
            (mimiFallbackWidgetDimensions.x * 0.5f) + mimiFallbackSpacingDimensions.x;

        MimiText("<- Opens Submenu", NULL, &mimiAlignmentBC, &mimiAlignmentBC);

        mimiActiveContext->cursor.x = cursorInitialPosition.x;

        MimiSpacing(NULL);

        if (submenu == 1)
        {
            if (MimiButton("I'm a button!", NULL, NULL, NULL)) printf("Hello World!\n");

            mimiActiveContext->cursor.y -= mimiFallbackWidgetDimensions.y;
            mimiActiveContext->cursor.x +=
                (mimiFallbackWidgetDimensions.x * 0.5f) + mimiFallbackSpacingDimensions.x;

            MimiText("<- Prints \"Hello World!\"", NULL, &mimiAlignmentBC, &mimiAlignmentBC);

            mimiActiveContext->cursor.x = cursorInitialPosition.x;
            MimiSpacing(NULL);
            MimiSpacing(NULL);
        }

        if (MimiButton("I'm a button!", NULL, NULL, NULL)) brain->isRunning = 0;

        mimiActiveContext->cursor.y -= mimiFallbackWidgetDimensions.y;
        mimiActiveContext->cursor.x +=
            (mimiFallbackWidgetDimensions.x * 0.5f) + mimiFallbackSpacingDimensions.x;

        MimiText("<- Exits Program", NULL, &mimiAlignmentBC, &mimiAlignmentBC);

        mimiActiveContext->cursor.x = cursorInitialPosition.x;
        MimiSpacing(NULL);

    }
    MimiEnd();
