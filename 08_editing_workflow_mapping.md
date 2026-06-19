# Editing Workflow Mapping

This document outlines the standard step-by-step user journey from project creation to export, demonstrating parity with the CapCut desktop experience.

## Step 1: Project Creation
1. User launches Aicut. The Home Interface appears.
2. User clicks "New Project". 
3. The main 4-panel workspace opens. An empty SQLite database is initialized in the background.

## Step 2: Import & Proxy Generation
1. User drags and drops media from a Linux file manager (Dolphin/Nautilus) into the Media Library panel.
2. *Aicut Feature*: The user has configured Proxy generation for 720p. Background FFmpeg processes immediately start transcoding the imported 4K files to 720p proxy files.
3. Media thumbnails populate the grid.

## Step 3: Assembly (The Main Track)
1. User drags clips from the Media Library onto the Timeline.
2. Clips snap into the Main Track. Magnet is ON by default, so they butt up against each other automatically.
3. User scrubs the timeline using the ruler or JKL keys.
4. User presses `Ctrl+E` to split bad takes and `Backspace` to delete. The timeline ripples automatically.

## Step 4: Overlays & B-Roll
1. User drags B-roll footage to the space above the Main Track. A new overlay track is automatically created.
2. The overlay clip visually links to the main track clip below it.

## Step 5: Audio & Auto-Captions
1. User goes to the **Audio** tab, finds a Sound Effect, and drags it below the Main Track.
2. User clicks the **Text** tab, selects **Auto Captions**, and clicks "Create".
3. The local Whisper AI model processes the audio track and generates a new Captions track above the video.

## Step 6: Adjustments & Effects
1. User selects a clip. The **Adjustments Panel** (right) populates with Video properties.
2. User adjusts Scale and Position.
3. User goes to the **Effects** tab, finds "Film Grain", and drags it onto an overlay track to apply it globally.

## Step 7: Color Grading
1. User selects a clip, goes to the Adjustments Panel -> Color tab.
2. Adjusts contrast, saturation, and applies a custom `.cube` LUT.

## Step 8: Export
1. User clicks the Aqua "Export" button in the top right.
2. The Export Dialog appears.
3. User selects MP4, H.264 (Hardware encoded via VA-API), 4K resolution, and clicks Export.
4. Render queue processes the timeline using the GPU pipeline.
