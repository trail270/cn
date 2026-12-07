# cn

// ospf
enable
conf t
router ospf 1
network 0.0.0.0 255.255.255.255 area 0
end
wr

show ip route
show ip ospf neighbor
show ip ospf interface brief
show ip protocols

