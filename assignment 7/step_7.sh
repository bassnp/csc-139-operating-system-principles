echo ""
echo "step 7: create link and compare inodes"
ln -sf file3.txt file4.txt
ls -li file*.txt
echo ""