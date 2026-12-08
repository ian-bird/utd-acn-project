(ns hello)

(defn send-hello
  []
  "send a hello message to all neighbors"
  (main/send! {:type 'hello, :id main/*my-node-num*}))



(defn update-hello-table
  [hello-table get-time get-id new-row cur-time ids]
  "update the hello table based off new data / periodic updating.
   removes all expired rows, updated timestamps, add new rows."
  (->> hello-table
       (filter (fn [r]
                 ;; remove everything that has expired or is going to be
                 ;; replaced with a new entry by a fresh message.
                 (let [expiration-time (+ (* 30 1000) (get-time r))]
                   (and (< cur-time expiration-time)
                        (not (some #{(get-id r)} ids))))))
       (concat (map new-row ids (repeat cur-time)))))


(update-hello-table [{:time 0, :id 10}]
                    :time
                    :id
                    (fn [id t] {:time t, :id id})
                    (main/now)
                    [1 2 3])
