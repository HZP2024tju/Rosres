#!/bin/bash

rm -rf build/ devel/ .git/
git init
git remote add nerd git@github.com:HZP2024tju/Rosres.git
git add .
git commit -m "damn"
git push --set-upstream nerd master -f