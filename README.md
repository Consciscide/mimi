# mimi (Minimal Immediate Mode Interface)

### What is mimi, and who is it for?
- mimi is a SDL3 based Immediate Mode GUI library written in c.
- mimi isn't for everyone, it is more for people who just want a simple/minimal GUI library that just works.

### Features
- Custom Font Support
- Custom Theme Support
- Keyboard Navigation

### What mimi doesn't have
- Context Alignment
- Mouse Navigation

### Simple mimi code example
    Vector2 windowCenter = {brain->windowWidth * 0.5f, brain->windowHeight * 0.5f};
    
    // Comvined dimensions of all widgets
    Vector2 combinedDimensions = {0.0f, (mimiDimensionDC.y * 3.0f) + (mimiDimensionAB.y * 1.0f)};

    MimiBegin(
        brain->renderer,
        &(Vector2){windowCenter.x + combinedDimensions.x, windowCenter.y - combinedDimensions.y},
        defaultFont, NULL);
    {
        MimiText("Example Program", NULL, NULL, NULL);
        MimiText("(Press arrow keys to navigate)", NULL, NULL, NULL);
        MimiSpacing(NULL);

        // Set cursor's x axis to the window's center offset to the left
        mimiActiveContext->cursor.x = windowCenter.x - mimiDimensionBA.x * 0.125f;

        if (MimiButton("printf(\"\\nHello World!\");", &mimiDimensionEC, &mimiAlignmentAC, NULL))
            printf("\nHello World!");

        // Set cursor's x axis to the window's center offset to the right
        mimiActiveContext->cursor.x = windowCenter.x + mimiDimensionBA.x * 0.125f;

        // Offset cursor's y axis by one widget height
        mimiActiveContext->cursor.y -= mimiDimensionEC.y;

        if (MimiButton("Exit Program", &mimiDimensionEC, &mimiAlignmentBC, NULL))
            brain->isRunning = 0;
    }
    MimiEnd();
<img width="957" height="528" alt="image" src="https://github.com/user-attachments/assets/df7720fb-4cb8-47d7-8a11-d99ba696041e" />
