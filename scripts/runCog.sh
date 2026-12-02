#!/bin/zsh
script_dir=$(dirname $(realpath "$0"))

cd "$script_dir/.."
if [ ! -d ".venv" ]; then
    python3 -m venv .venv
    source .venv/bin/activate
    pip install cogapp
    pip install Jinja2
else
    source .venv/bin/activate
fi


cd "$script_dir/.."
cd MidiRouterClientCli/Bal/RtMidiRouterLib/MidiClient/genPrpt
cog -r *.hpp

cd "$script_dir/.."
cd MidiRouterClientCli/Bal
cog -r BalDataPrivate.h BalDataPrivate.cpp BalData.h BalData.cpp BalDataStorePrivate.h BalDataStorePrivate.cpp

cd "$script_dir/.."
cd MidiRouterClientCli
cog -r CMakeLists.txt

cd "$script_dir/.."
cd MidiRouterClientCli/Bal/RtMidiRouterLib
cog -r CMakeLists.txt

cd "$script_dir/.."
cd MidiRouterClientCli/Bal/RtMidiRouterLib/MidiClient
cog -r CMakeLists.txt

cd "$script_dir/.."
cog -r CMakeLists.txt

cd "$script_dir/.."
cd Design/DesignContent
python3 genQmlDirAndCMake.py

cd "$script_dir/.."
cd Design/DesignContent
cog -r TextAreaWithTagsDialog.qml
