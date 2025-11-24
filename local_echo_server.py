#!/usr/bin/env python3
"""
Simple WebSocket Echo Server for Testing
Runs on localhost:8080 - no network restrictions!
"""

import asyncio
import websockets

async def echo_handler(websocket, path):
    """Echo back any message received"""
    print(f"Client connected from {websocket.remote_address}")
    try:
        async for message in websocket:
            print(f"Received: {message}")
            # Echo the message back
            await websocket.send(message)
            print(f"Echoed back: {message}")
    except websockets.exceptions.ConnectionClosed:
        print("Client disconnected")

async def main():
    print("=" * 50)
    print("WebSocket Echo Server Starting...")
    print("=" * 50)
    print("Listening on: ws://localhost:8765")
    print("Press Ctrl+C to stop")
    print("=" * 50)
    
    async with websockets.serve(echo_handler, "localhost", 8765):
        await asyncio.Future()  # Run forever

if __name__ == "__main__":
    try:
        asyncio.run(main())
    except KeyboardInterrupt:
        print("\nServer stopped")
